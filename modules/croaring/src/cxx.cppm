// mcpplibs.mwrap.croaring.cxx — the C++ classes of <roaring/roaring.hh>, <roaring/roaring64.hh> and
// <roaring/roaring64map.hh>, under their upstream names in namespace roaring.
module;
#include <roaring/roaring.hh>
#include <roaring/roaring64.hh>
#include <roaring/roaring64map.hh>

export module mcpplibs.mwrap.croaring.cxx;

export namespace roaring {
using ::roaring::BulkContext;
using ::roaring::Roaring;
using ::roaring::Roaring64;
using ::roaring::Roaring64ConstIterator;
using ::roaring::Roaring64Map;
using ::roaring::Roaring64MapSetBitBiDirectionalIterator;
using ::roaring::RoaringSetBitBiDirectionalIterator;
}  // namespace roaring
