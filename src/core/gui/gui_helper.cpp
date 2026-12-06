#include "gui_helper.hpp"
#include "../logging/logger.hpp"

[[nodiscard]] auto gui_config::is_valid() noexcept -> bool {
    return window != nullptr && GLSL_version != nullptr && GLSL_version[0] != '\0';
}

[[nodiscard]] auto gui_helper::guiInit(gui_config &config) -> bool {

    if (!config.is_valid()) {
        KFATAL("given config is not valid");
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags = ImGuiConfigFlags_NavEnableKeyboard;  // Enable Keyboard Controls

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(config.window, true);
    ImGui_ImplOpenGL3_Init(config.GLSL_version);
    return true;
}

void gui_helper::guiShutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    m_gui_active=false;
    m_gui_shown=false;
}

gui_helper::gui_helper(gui_config &config, bool show): m_gui_active(guiInit(config)) {
    if (m_gui_active) {
        m_gui_shown = show;
    }
}

gui_helper::~gui_helper() {
    guiShutdown();
}