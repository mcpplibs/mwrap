// mcpplibs.mwrap.nanoflann — nanoflann (k-d trees for nearest-neighbour search in any number of dimensions, header
// only), as a C++ module. Every exported name is the upstream entity of namespace nanoflann, unchanged, as
// tools/surface.py derives it (nanoflann::detail left out); the macros are in the .macros module, re-exported here.
module;
#include <nanoflann.hpp>

export module mcpplibs.mwrap.nanoflann;

export import mcpplibs.mwrap.nanoflann.macros;

export namespace nanoflann {
// types
using ::nanoflann::BoxResultSet;
using ::nanoflann::CoordTopology;
using ::nanoflann::IndexDist_Sorter;
using ::nanoflann::KDTreeBaseClass;
using ::nanoflann::KDTreeEigenMatrixAdaptor;
using ::nanoflann::KDTreeIncrementalIndexParams;
using ::nanoflann::KDTreeSingleIndexAdaptor;
using ::nanoflann::KDTreeSingleIndexAdaptorFlags;
using ::nanoflann::KDTreeSingleIndexAdaptorParams;
using ::nanoflann::KDTreeSingleIndexDynamicAdaptor;
using ::nanoflann::KDTreeSingleIndexDynamicAdaptor_;
using ::nanoflann::KDTreeSingleIndexIncrementalAdaptor;
using ::nanoflann::KDTreeSingleIndexIncrementalAdaptorMT;
using ::nanoflann::KNNResultSet;
using ::nanoflann::L1_Adaptor;
using ::nanoflann::L2_Adaptor;
using ::nanoflann::L2_Simple_Adaptor;
using ::nanoflann::Linf_Adaptor;
using ::nanoflann::Manifold_Adaptor;
using ::nanoflann::Metric;
using ::nanoflann::PooledAllocator;
using ::nanoflann::Product;
using ::nanoflann::RKNNResultSet;
using ::nanoflann::RadiusResultSet;
using ::nanoflann::ResultItem;
using ::nanoflann::Rn;
using ::nanoflann::S2;
using ::nanoflann::SE2;
using ::nanoflann::SE3;
using ::nanoflann::SO2;
using ::nanoflann::SO3;
using ::nanoflann::SearchParameters;
using ::nanoflann::Sn;
using ::nanoflann::Torus;
using ::nanoflann::array_or_vector;
using ::nanoflann::default_init_allocator;
using ::nanoflann::has_assign;
using ::nanoflann::has_resize;
using ::nanoflann::is_manifold_metric;
using ::nanoflann::is_max_metric;
using ::nanoflann::metric_L1;
using ::nanoflann::metric_L2;
using ::nanoflann::metric_L2_Simple;
using ::nanoflann::metric_Linf;
using ::nanoflann::metric_Manifold;
// functions
using ::nanoflann::angle_to_chord_sq;
using ::nanoflann::assign;
using ::nanoflann::chord_sq_to_angle;
using ::nanoflann::has_flag;
using ::nanoflann::load_value;
using ::nanoflann::make_topology_table;
using ::nanoflann::operator&;
using ::nanoflann::pi_const;
using ::nanoflann::resize;
using ::nanoflann::save_value;
using ::nanoflann::so2_signed_diff;
}
