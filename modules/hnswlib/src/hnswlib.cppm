// mcpplibs.mwrap.hnswlib — header-only HNSW approximate nearest-neighbor vector search library.
module;
#include <hnswlib/hnswlib.h>

export module mcpplibs.mwrap.hnswlib;

export namespace hnswlib {
// types
using ::hnswlib::AlgorithmInterface;
using ::hnswlib::BaseFilterFunctor;
using ::hnswlib::BaseMultiVectorSpace;
using ::hnswlib::BaseSearchStopCondition;
using ::hnswlib::BruteforceSearch;
using ::hnswlib::DISTFUNC;
using ::hnswlib::EpsilonSearchStopCondition;
using ::hnswlib::HierarchicalNSW;
using ::hnswlib::InnerProductSpace;
using ::hnswlib::L2Space;
using ::hnswlib::L2SpaceI;
using ::hnswlib::MultiVectorInnerProductSpace;
using ::hnswlib::MultiVectorL2Space;
using ::hnswlib::MultiVectorSearchStopCondition;
using ::hnswlib::SpaceInterface;
using ::hnswlib::VisitedList;
using ::hnswlib::VisitedListPool;
using ::hnswlib::labeltype;
using ::hnswlib::linklistsizeint;
using ::hnswlib::pairGreater;
using ::hnswlib::tableint;
using ::hnswlib::vl_type;
// functions
using ::hnswlib::readBinaryPOD;
using ::hnswlib::writeBinaryPOD;
}
