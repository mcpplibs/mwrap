// tinygltf-fs: default stdio file I/O enabled via TINYGLTF3_ENABLE_FS.
import std;
import mcpplibs.mwrap.tinygltf;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest stdio_file_round_trip{"writes and parses a GLB file with default stdio callbacks", [] {
    constexpr std::string_view kMinimal = R"json({
      "asset": { "version": "2.0", "generator": "mwrap-tinygltf-fs" },
      "scene": 0,
      "scenes": [{ "name": "FileScene", "nodes": [0] }],
      "nodes": [{ "name": "FileNode" }]
    })json";

    tinygltf3::Model model;
    tinygltf3::ErrorStack errors;
    expect(fatal(eq(tinygltf3::parse(model, errors,
                                     reinterpret_cast<const std::uint8_t*>(kMinimal.data()),
                                     kMinimal.size()),
                    TG3_OK)));

    const auto path = std::filesystem::temp_directory_path() / "mwrap_tinygltf_fs_roundtrip.glb";
    const std::string path_str = path.string();

    tg3_write_options wopts{};
    tg3_write_options_init(&wopts);
    wopts.write_binary = 1;
    expect(fatal(eq(tg3_write_to_file(model.get(), errors.get(),
                                      path_str.c_str(), static_cast<std::uint32_t>(path_str.size()),
                                      &wopts),
                    TG3_OK)));

    tinygltf3::Model reloaded;
    tg3_error_code err = tinygltf3::parse_file(reloaded, errors, path_str.c_str());
    std::error_code ec;
    std::filesystem::remove(path, ec);

    expect(fatal(eq(err, TG3_OK)));
    expect(eq(reloaded->nodes_count, 1u));
    expect(eq(tg3_str_equals_cstr(reloaded->nodes[0].name, "FileNode"), 1));
}};
