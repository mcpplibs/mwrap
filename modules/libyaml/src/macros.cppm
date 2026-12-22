// mcpplibs.mwrap.libyaml.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::libyaml::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#include <yaml.h>

namespace mwrap_libyaml_capture {
inline constexpr auto value_YAML_BOOL_TAG = (YAML_BOOL_TAG);
inline constexpr auto value_YAML_DEFAULT_MAPPING_TAG = (YAML_DEFAULT_MAPPING_TAG);
inline constexpr auto value_YAML_DEFAULT_SCALAR_TAG = (YAML_DEFAULT_SCALAR_TAG);
inline constexpr auto value_YAML_DEFAULT_SEQUENCE_TAG = (YAML_DEFAULT_SEQUENCE_TAG);
inline constexpr auto value_YAML_FLOAT_TAG = (YAML_FLOAT_TAG);
inline constexpr auto value_YAML_INT_TAG = (YAML_INT_TAG);
inline constexpr auto value_YAML_MAP_TAG = (YAML_MAP_TAG);
inline constexpr auto value_YAML_NULL_TAG = (YAML_NULL_TAG);
inline constexpr auto value_YAML_SEQ_TAG = (YAML_SEQ_TAG);
inline constexpr auto value_YAML_STR_TAG = (YAML_STR_TAG);
inline constexpr auto value_YAML_TIMESTAMP_TAG = (YAML_TIMESTAMP_TAG);
}  // namespace mwrap_libyaml_capture

#undef YAML_BOOL_TAG
#undef YAML_DEFAULT_MAPPING_TAG
#undef YAML_DEFAULT_SCALAR_TAG
#undef YAML_DEFAULT_SEQUENCE_TAG
#undef YAML_FLOAT_TAG
#undef YAML_INT_TAG
#undef YAML_MAP_TAG
#undef YAML_NULL_TAG
#undef YAML_SEQ_TAG
#undef YAML_STR_TAG
#undef YAML_TIMESTAMP_TAG

export module mcpplibs.mwrap.libyaml.macros;

export namespace mcpplibs::mwrap::libyaml::macros {
inline constexpr auto YAML_BOOL_TAG = mwrap_libyaml_capture::value_YAML_BOOL_TAG;
inline constexpr auto YAML_DEFAULT_MAPPING_TAG = mwrap_libyaml_capture::value_YAML_DEFAULT_MAPPING_TAG;
inline constexpr auto YAML_DEFAULT_SCALAR_TAG = mwrap_libyaml_capture::value_YAML_DEFAULT_SCALAR_TAG;
inline constexpr auto YAML_DEFAULT_SEQUENCE_TAG = mwrap_libyaml_capture::value_YAML_DEFAULT_SEQUENCE_TAG;
inline constexpr auto YAML_FLOAT_TAG = mwrap_libyaml_capture::value_YAML_FLOAT_TAG;
inline constexpr auto YAML_INT_TAG = mwrap_libyaml_capture::value_YAML_INT_TAG;
inline constexpr auto YAML_MAP_TAG = mwrap_libyaml_capture::value_YAML_MAP_TAG;
inline constexpr auto YAML_NULL_TAG = mwrap_libyaml_capture::value_YAML_NULL_TAG;
inline constexpr auto YAML_SEQ_TAG = mwrap_libyaml_capture::value_YAML_SEQ_TAG;
inline constexpr auto YAML_STR_TAG = mwrap_libyaml_capture::value_YAML_STR_TAG;
inline constexpr auto YAML_TIMESTAMP_TAG = mwrap_libyaml_capture::value_YAML_TIMESTAMP_TAG;
}  // namespace mcpplibs::mwrap::libyaml::macros
