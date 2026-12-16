// mcpplibs.mwrap.cgltf.write — cgltf's writer (<cgltf_write.h>): a parsed or built cgltf_data
// back to glTF JSON, to a file or to memory. The upstream globals, unchanged.
// Written by tools/surface.py from the header.
module;
#include <cgltf_write.h>

export module mcpplibs.mwrap.cgltf.write;

export using ::cgltf_write_file;
export using ::cgltf_write;
