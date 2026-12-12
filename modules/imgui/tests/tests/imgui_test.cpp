
import std;
import mcpplibs.mwrap.imgui.core;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest im_gui_core_module_test_exposes_version{"exposes version", tag{"im gui core module test"}, [] {
    const char* version = ImGui::GetVersion();
    expect(fatal(ne(version, nullptr)));
    expect(!(std::string_view(version).empty()));
}};

UTest im_gui_core_module_test_creates_and_destroys_context{"creates and destroys context", tag{"im gui core module test"}, [] {
    ImGuiContext* context = ImGui::CreateContext();
    expect(fatal(ne(context, nullptr)));

    ImGui::SetCurrentContext(context);
    expect(eq(ImGui::GetCurrentContext(), context));

    ImGui::DestroyContext(context);
}};

UTest im_gui_core_module_test_exposes_frame_and_widget_api{"exposes frame and widget api", tag{"im gui core module test"}, [] {
    ImGuiContext* context = ImGui::CreateContext();
    expect(fatal(ne(context, nullptr)));
    ImGui::SetCurrentContext(context);

    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2 { 320.0f, 240.0f };
    unsigned char* fontPixels = nullptr;
    int fontWidth = 0;
    int fontHeight = 0;
    io.Fonts->GetTexDataAsRGBA32(&fontPixels, &fontWidth, &fontHeight);
    expect(fatal(ne(fontPixels, nullptr)));
    expect(gt(fontWidth, 0));
    expect(gt(fontHeight, 0));

    ImGui::NewFrame();
    bool open = true;
    expect(ImGui::Begin("mcpp imgui", &open));
    expect(!(ImGui::Button("button")));
    ImGui::TextUnformatted("hello");
    ImGui::End();
    ImGui::Render();

    ImDrawData* drawData = ImGui::GetDrawData();
    expect(fatal(ne(drawData, nullptr)));

    ImGui::DestroyContext(context);
}};
