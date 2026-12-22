// A unit that includes <wslay/wslay.h> and imports the module: every #include before the first import. The header's
// macros are active here, so wslay_is_ctrl_frame is the header's.
#include <wslay/wslay.h>
#include <cstdint>
#include <string_view>
import mcpplibs.mwrap.wslay;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    expect(eq(wslay_is_ctrl_frame(WSLAY_PING), 1));
    expect(eq(std::string_view{WSLAY_VERSION}, std::string_view{"1.1.1"}));
    wslay_event_callbacks callbacks{};
    wslay_event_context_ptr context = nullptr;
    expect(eq(wslay_event_context_server_init(&context, &callbacks, nullptr), 0));
    expect(wslay_event_want_read(context) != 0);
    wslay_event_context_free(context);
}};
