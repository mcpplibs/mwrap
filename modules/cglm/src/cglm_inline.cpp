// The static inline (CGLM_INLINE) helpers of <cglm/call/vec3.h> and <cglm/call/vec4.h>,
// each calling upstream's body.
module;
#include <cglm/call.h>

module mcpplibs.mwrap.cglm;

namespace mcpplibs::mwrap::cglm {

void glmc_vec3_mix(vec3 from, vec3 to, float t, vec3 dest) {
    ::glmc_vec3_mix(from, to, t, dest);
}

void glmc_vec3_mixc(vec3 from, vec3 to, float t, vec3 dest) {
    ::glmc_vec3_mixc(from, to, t, dest);
}

void glmc_vec4_mix(vec4 from, vec4 to, float t, vec4 dest) {
    ::glmc_vec4_mix(from, to, t, dest);
}

void glmc_vec4_mixc(vec4 from, vec4 to, float t, vec4 dest) {
    ::glmc_vec4_mixc(from, to, t, dest);
}

}  // namespace mcpplibs::mwrap::cglm
