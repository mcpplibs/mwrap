import std;
import mcpplibs.mwrap.tinyobjloader;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest obj_reader_api{"ObjReader parses vertices, normals, texcoords, materials and faces", tag{"obj"}, [] {
    const std::string obj =
        "mtllib tri.mtl\n"
        "o tri\n"
        "v 0.0 0.0 0.0\n"
        "v 1.0 0.0 0.0\n"
        "v 0.0 1.0 0.0\n"
        "v 1.0 1.0 0.0\n"
        "vn 0.0 0.0 1.0\n"
        "vt 0.0 0.0\n"
        "vt 1.0 0.0\n"
        "vt 0.0 1.0\n"
        "vt 1.0 1.0\n"
        "usemtl red\n"
        "f 1/1/1 2/2/1 3/3/1 4/4/1\n";
    const std::string mtl =
        "newmtl red\n"
        "Kd 1.0 0.0 0.0\n"
        "Ka 0.1 0.0 0.0\n"
        "Ns 32.0\n"
        "d 0.8\n";

    tinyobj::ObjReaderConfig cfg;
    cfg.triangulate = true;
    tinyobj::ObjReader reader;
    expect(reader.ParseFromString(obj, mtl, cfg));
    expect(reader.Valid());
    expect(reader.Error().empty());

    const auto& attrib = reader.GetAttrib();
    expect(eq(attrib.vertices.size(), std::size_t{12}));
    expect(eq(attrib.normals.size(), std::size_t{3}));
    expect(eq(attrib.texcoords.size(), std::size_t{8}));

    const auto& shapes = reader.GetShapes();
    expect(eq(shapes.size(), std::size_t{1}));
    expect(eq(shapes[0].name, std::string{"tri"}));
    expect(eq(shapes[0].mesh.num_face_vertices.size(), std::size_t{2}));
    expect(eq(shapes[0].mesh.indices.size(), std::size_t{6}));
    expect(eq(shapes[0].mesh.material_ids[0], 0));

    const auto& mats = reader.GetMaterials();
    expect(eq(mats.size(), std::size_t{1}));
    expect(eq(mats[0].name, std::string{"red"}));
    expect(near(mats[0].diffuse[0], 1.0f, 1e-6f));
    expect(near(mats[0].dissolve, 0.8f, 1e-6f));
}};

UTest load_obj_stream_api{"LoadObj with MaterialStreamReader and WarningMessage", tag{"obj"}, [] {
    std::istringstream obj(
        "mtllib test.mtl\n"
        "v 0 0 0\nv 2 0 0\nv 0 2 0\n"
        "usemtl mat0\n"
        "f 1 2 3\n");
    std::istringstream mtl("newmtl mat0\nKd 0.2 0.4 0.6\n");
    tinyobj::MaterialStreamReader mat_reader(mtl);

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn;
    std::string err;

    expect(tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, &obj, &mat_reader, true));
    expect(err.empty());
    expect(eq(attrib.vertices.size(), std::size_t{9}));
    expect(eq(shapes.size(), std::size_t{1}));
    expect(eq(materials.size(), std::size_t{1}));
    expect(near(materials[0].diffuse[2], 0.6f, 1e-6f));
}};

UTest load_obj_callback_api{"LoadObjWithCallback reports vertices and faces", tag{"callback"}, [] {
    struct State {
        int verts = 0;
        int faces = 0;
    } state;

    tinyobj::callback_t cb;
    cb.vertex_cb = [](void* ud, tinyobj::real_t, tinyobj::real_t, tinyobj::real_t, tinyobj::real_t) {
        static_cast<State*>(ud)->verts++;
    };
    cb.index_cb = [](void* ud, tinyobj::index_t*, int) {
        static_cast<State*>(ud)->faces++;
    };

    std::istringstream obj("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n");
    std::string warn;
    std::string err;
    expect(tinyobj::LoadObjWithCallback(obj, cb, &state, nullptr, &warn, &err));
    expect(err.empty());
    expect(eq(state.verts, 3));
    expect(eq(state.faces, 1));
}};

UTest arena_and_error_api{"LoadMtl and invalid OBJ/material error handling", tag{"error"}, [] {
    std::istringstream mtl("newmtl m\nKd 0.5 0.5 0.5\n");
    std::map<std::string, int> mat_map;
    std::vector<tinyobj::material_t> mats;
    std::string warn;
    std::string err;
    tinyobj::LoadMtl(&mat_map, &mats, &mtl, &warn, &err);
    expect(eq(mats.size(), std::size_t{1}));
    expect(eq(mat_map.at("m"), 0));

    tinyobj::ObjReader reader;
    expect(reader.ParseFromString("v 0 0 0\nf 1 2 3\n", ""));
    expect(!reader.Warning().empty());
}};
