import std;
import mcpplibs.mwrap.libgit2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libgit2::macros;
namespace fs = std::filesystem;

namespace {

// The library, for the length of a case, without the machine's own git configuration: Git for Windows
// sets core.autocrlf, and a checkout then writes other bytes than were committed.
struct library {
    library() {
        git_libgit2_init();
        for (const int level : {GIT_CONFIG_LEVEL_PROGRAMDATA, GIT_CONFIG_LEVEL_SYSTEM, GIT_CONFIG_LEVEL_XDG, GIT_CONFIG_LEVEL_GLOBAL})
            git_libgit2_opts(GIT_OPT_SET_SEARCH_PATH, level, "");
    }
    ~library() { git_libgit2_shutdown(); }
};

template<auto Free>
struct release {
    void operator()(auto* p) const { Free(p); }
};
template<typename T, auto Free>
using owned = std::unique_ptr<T, release<Free>>;

using repository = owned<git_repository, git_repository_free>;
using signature  = owned<git_signature, git_signature_free>;

std::string last_error() {
    const auto* e = git_error_last();
    return e && e->message ? e->message : "no error";
}

// A directory of the case, gone after it.
struct scratch {
    fs::path dir = fs::temp_directory_path() / std::format("mwrap-libgit2-{:x}", std::random_device{}());
    scratch() { fs::create_directories(dir); }
    ~scratch() {
        std::error_code ec;
        // Git's objects are read-only files, which Windows does not remove.
        for (const auto& e : fs::recursive_directory_iterator(dir, ec))
            fs::permissions(e.path(), fs::perms::owner_write, fs::perm_options::add, ec);
        fs::remove_all(dir, ec);
    }
};

std::string hex(const git_oid& id) {
    std::array<char, GIT_OID_SHA1_HEXSIZE + 1> text{};
    git_oid_tostr(text.data(), text.size(), &id);
    return text.data();
}

// `name` holding `text`, staged and committed on HEAD.
git_oid commit(git_repository* repo, const fs::path& work, const char* name, std::string_view text, const char* message) {
    std::ofstream(work / name, std::ios::binary) << text;
    git_index* index = nullptr;
    expect(fatal(eq(git_repository_index(&index, repo), 0))) << last_error();
    git_oid tree_id{};
    expect(fatal(eq(git_index_add_bypath(index, name), 0))) << last_error();
    expect(fatal(eq(git_index_write_tree(&tree_id, index), 0))) << last_error();
    expect(fatal(eq(git_index_write(index), 0))) << last_error();
    git_index_free(index);

    git_tree* tree = nullptr;
    expect(fatal(eq(git_tree_lookup(&tree, repo, &tree_id), 0))) << last_error();
    git_signature* who = nullptr;
    expect(fatal(eq(git_signature_new(&who, "mwrap", "mwrap@example.invalid", 1'700'000'000, 0), 0))) << last_error();
    const signature by{who};

    git_oid parent_id{}, id{};
    git_commit* parent = nullptr;
    if (git_reference_name_to_id(&parent_id, repo, "HEAD") == 0)
        expect(fatal(eq(git_commit_lookup(&parent, repo, &parent_id), 0))) << last_error();
    const git_commit* parents[] = {parent};
    expect(fatal(eq(git_commit_create(&id, repo, "HEAD", by.get(), by.get(), nullptr, message, tree, parent ? 1 : 0, parents), 0))) << last_error();
    git_commit_free(parent);
    git_tree_free(tree);
    return id;
}

std::string read(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

}  // namespace

UTest the_library_is_the_headers{"the version and the features of the library", tag{"api"}, [] {
    const library lib;
    int major = 0, minor = 0, revision = 0;
    expect(eq(git_libgit2_version(&major, &minor, &revision), 0));
    expect(eq(major, LIBGIT2_VERSION_MAJOR));
    expect(eq(minor, LIBGIT2_VERSION_MINOR));
    expect(eq(revision, LIBGIT2_VERSION_REVISION));
    const int features = git_libgit2_features();
    expect((features & GIT_FEATURE_THREADS) != 0);
    expect((features & GIT_FEATURE_HTTPS) != 0);
}};

UTest a_history_is_written_and_read{"a history is written and read", tag{"api"}, [] {
    const library lib;
    const scratch tmp;
    git_repository* made = nullptr;
    expect(fatal(eq(git_repository_init(&made, tmp.dir.string().c_str(), 0), 0))) << last_error();
    const repository repo{made};
    const auto first = commit(repo.get(), tmp.dir, "a.txt", "one\n", "first");
    const auto second = commit(repo.get(), tmp.dir, "a.txt", "two\n", "second");

    git_revwalk* walk = nullptr;
    expect(fatal(eq(git_revwalk_new(&walk, repo.get()), 0))) << last_error();
    git_revwalk_sorting(walk, GIT_SORT_TOPOLOGICAL);
    expect(fatal(eq(git_revwalk_push_head(walk), 0))) << last_error();
    std::vector<std::string> seen;
    for (git_oid id{}; git_revwalk_next(&id, walk) == 0;) seen.push_back(hex(id));
    git_revwalk_free(walk);
    expect(seen == std::vector{hex(second), hex(first)});

    git_repository* absent = nullptr;
    expect(eq(git_repository_open(&absent, (tmp.dir / "absent").string().c_str()), static_cast<int>(GIT_ENOTFOUND)));
    expect(absent == nullptr);
}};

// What a package manager does with a repository: clone it, take one commit, know where it stands.
UTest a_clone_is_taken_to_a_commit{"a clone is taken to a commit", tag{"api"}, [] {
    const library lib;
    const scratch tmp;
    const auto origin = tmp.dir / "origin", copy = tmp.dir / "copy";
    git_repository* made = nullptr;
    expect(fatal(eq(git_repository_init(&made, origin.string().c_str(), 0), 0))) << last_error();
    const repository source{made};
    const auto first = commit(source.get(), origin, "a.txt", "one\n", "first");
    commit(source.get(), origin, "a.txt", "two\n", "second");

    git_clone_options options = GIT_CLONE_OPTIONS_INIT;
    git_repository* cloned = nullptr;
    expect(fatal(eq(git_clone(&cloned, origin.string().c_str(), copy.string().c_str(), &options), 0))) << last_error();
    const repository repo{cloned};
    expect(eq(read(copy / "a.txt"), std::string{"two\n"}));

    git_object* at = nullptr;
    expect(fatal(eq(git_revparse_single(&at, repo.get(), hex(first).c_str()), 0))) << last_error();
    git_checkout_options checkout = GIT_CHECKOUT_OPTIONS_INIT;
    checkout.checkout_strategy = GIT_CHECKOUT_FORCE;
    expect(fatal(eq(git_checkout_tree(repo.get(), at, &checkout), 0))) << last_error();
    expect(fatal(eq(git_repository_set_head_detached(repo.get(), git_object_id(at)), 0))) << last_error();
    git_object_free(at);
    expect(eq(read(copy / "a.txt"), std::string{"one\n"}));
    expect(eq(git_repository_head_detached(repo.get()), 1));
}};

// <git2/sys/transport.h>: a program that has its own network stack serves a scheme with it.
UTest a_program_supplies_a_transport{"a program supplies a transport", tag{"sys"}, [] {
    const library lib;
    static std::string asked;
    const auto refuse = [](git_transport**, git_remote* remote, void*) -> int {
        asked = git_remote_url(remote);
        git_error_set_str(GIT_ERROR_NET, "no network here");
        return GIT_ERROR;
    };
    expect(fatal(eq(git_transport_register("mwrap", refuse, nullptr), 0))) << last_error();
    git_remote* remote = nullptr;
    expect(fatal(eq(git_remote_create_detached(&remote, "mwrap://host/repository"), 0))) << last_error();
    expect(git_remote_connect(remote, GIT_DIRECTION_FETCH, nullptr, nullptr, nullptr) < 0);
    expect(eq(last_error(), std::string{"no network here"}));
    expect(eq(asked, std::string{"mwrap://host/repository"}));
    git_remote_free(remote);
    expect(eq(git_transport_unregister("mwrap"), 0));
}};
