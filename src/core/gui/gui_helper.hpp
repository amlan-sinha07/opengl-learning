#pragma once

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <concepts>
#include <utility>

struct gui_config {
    GLFWwindow *window = nullptr;
    const char *GLSL_version = "#version 450 core";

    [[nodiscard]] auto is_valid() noexcept -> bool;
};

class gui_helper {
public:
    gui_helper(const gui_helper &) = delete;
    gui_helper(gui_helper &&) = delete;
    auto operator=(const gui_helper &) -> gui_helper & = delete;
    auto operator=(gui_helper &&) -> gui_helper & = delete;
    gui_helper(gui_config &config, bool show_gui);

    [[nodiscard]] auto guiInit(gui_config &config) -> bool;

    template <typename... Arg, std::invocable<Arg...> ExternalDraw>
    void guiRender(ExternalDraw &&draw_this, Arg &&...config) {
        // show if only true
        if (m_gui_shown) {
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            std::forward<ExternalDraw>(draw_this)(std::forward<Arg...>(config)...);

            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        }
    }

    ~gui_helper();

    void setShouldShow(const bool &show_gui) { m_gui_shown = show_gui; }

    [[nodiscard]] auto getShouldShow() -> bool { return m_gui_shown; }

    void guiShutdown();

private:
    bool m_gui_shown;
    bool m_gui_active;
};