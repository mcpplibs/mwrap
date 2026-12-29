// Archives extracted by several threads: what belongs to the process -- the directory it is in, the mask of the files it
// makes -- stays as it is, and each archive's files are where they belong. (compat.libarchive states openat, fstatat and
// unlinkat, and asks for the mask once.)
import std;
import mcpplibs.mwrap.libarchive;
import mcpplibs.mwrap.libarchive.macros;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace fs = std::filesystem;
using namespace mcpplibs::mwrap::libarchive::macros;

namespace {

constexpr int kEntries = 400;

std::string archive_of(std::string_view name) {
    std::string bytes(8 << 20, '\0');
    std::size_t used = 0;
    auto* out = archive_write_new();
    archive_write_set_format_pax_restricted(out);
    archive_write_open_memory(out, bytes.data(), bytes.size(), &used);
    for (int i = 0; i != kEntries; ++i) {
        const auto path = std::format("a/b{}/c/{}-{}", i % 7, name, i);
        const auto text = std::format("{} {}", name, i);
        auto* entry = archive_entry_new();
        archive_entry_set_pathname(entry, path.c_str());
        archive_entry_set_size(entry, static_cast<la_int64_t>(text.size()));
        archive_entry_set_filetype(entry, AE_IFREG);
        archive_entry_set_perm(entry, 0644);
        archive_write_header(out, entry);
        archive_write_data(out, text.data(), text.size());
        archive_entry_free(entry);
    }
    archive_write_close(out);
    archive_write_free(out);
    bytes.resize(used);
    return bytes;
}

// The first thing that went wrong; empty: all of it is there.
std::string extract(const std::string& bytes, const fs::path& to) {
    auto* in = archive_read_new();
    archive_read_support_format_all(in);
    archive_read_open_memory(in, bytes.data(), bytes.size());
    auto* out = archive_write_disk_new();
    archive_write_disk_set_options(out, ARCHIVE_EXTRACT_PERM | ARCHIVE_EXTRACT_SECURE_SYMLINKS | ARCHIVE_EXTRACT_SECURE_NODOTDOT);
    std::string wrong;
    archive_entry* entry = nullptr;
    while (wrong.empty() && archive_read_next_header(in, &entry) == ARCHIVE_OK) {
        const auto path = (to / archive_entry_pathname(entry)).string();
        archive_entry_set_pathname(entry, path.c_str());
        if (archive_write_header(out, entry) != ARCHIVE_OK) { wrong = archive_error_string(out); break; }
        const void* data = nullptr;
        std::size_t size = 0;
        la_int64_t offset = 0;
        while (archive_read_data_block(in, &data, &size, &offset) == ARCHIVE_OK) archive_write_data_block(out, data, size, offset);
        if (archive_write_finish_entry(out) != ARCHIVE_OK) wrong = archive_error_string(out);
    }
    archive_write_free(out);
    archive_read_free(in);
    return wrong;
}

}  // namespace

UTest libarchive_threads{"the libarchive writer leaves the process as it is", tag{"libarchive"}, [] {
    const auto room = fs::canonical(fs::temp_directory_path()) / std::format("mwrap-libarchive-{}", std::random_device{}());
    fs::create_directories(room);
    const auto here = fs::current_path();
    std::array<std::string, 4> wrong;
    std::atomic<int> running = static_cast<int>(wrong.size());
    std::vector<std::thread> threads;
    for (std::size_t i = 0; i != wrong.size(); ++i)
        threads.emplace_back([&, i] {
            const auto name = std::format("t{}", i);
            for (int round = 0; round != 4 && wrong[i].empty(); ++round) wrong[i] = extract(archive_of(name), room / name / std::to_string(round));
            --running;
        });
    // Beside them: files of this thread, made while entries are opened.
    int elsewhere = 0, open_to_all = 0;
    for (int made = 0; running != 0; ++made) {
        const auto file = room / std::format("own-{}", made % 64);
        std::error_code ec;
        fs::remove(file, ec);
        std::ofstream(file) << made;
        if ((fs::status(file).permissions() & fs::perms::others_write) != fs::perms::none) ++open_to_all;
        if (fs::current_path(ec) != here) ++elsewhere;
    }
    for (auto& thread : threads) thread.join();
    for (const auto& one : wrong) expect(eq(one, std::string{}));
    expect(eq(elsewhere, 0));
#if !defined(_WIN32)
    expect(eq(open_to_all, 0));
#endif
    for (std::size_t i = 0; i != wrong.size(); ++i) {
        const auto last = room / std::format("t{}", i) / "3" / std::format("a/b{}/c/t{}-{}", (kEntries - 1) % 7, i, kEntries - 1);
        std::string text;
        std::getline(std::ifstream(last), text);
        expect(eq(text, std::format("t{} {}", i, kEntries - 1)));
    }
    std::error_code ec;
    fs::remove_all(room, ec);
}};
