#include "keyboard.hpp"

#include <imgui.h>

#include "../../core/logging/logger.hpp"
#include "../window.hpp"

auto KeyBoard::keyIsPressed(int key) const noexcept -> bool {
    if (!isKeyValid(key)) {
        return false;
    }
    return m_pressed_keys.at(static_cast<std::size_t>(key));
}

auto KeyBoard::keyIsReleased(int key) const noexcept -> bool {
    if (!isKeyValid(key)) {
        return false;
    }
    return m_released_keys.at(static_cast<std::size_t>(key));
}

auto KeyBoard::keyIsUp(int key) const noexcept -> bool {
    if (!isKeyValid(key)) {
        return false;
    }
    return !m_held_keys.at(static_cast<std::size_t>(key));
}

auto KeyBoard::keyIsDown(int key) const noexcept -> bool {
    if (!isKeyValid(key)) {
        return false;
    }
    return m_held_keys.at(static_cast<std::size_t>(key));
}

auto KeyBoard::getLastKeyPressed() const noexcept -> int { return m_last_key_pressed; }

auto KeyBoard::onKeyEvents(int key, [[maybe_unused]] int scancode, int action,
                           [[maybe_unused]] int mods) noexcept -> void {
    if (!isKeyValid(key)) {
        return;
    }

    const auto idx = static_cast<std::size_t>(key);

    // Releases are always processed so a key cannot stay stuck if ImGui takes focus.
    if (action == GLFW_RELEASE) {
        const bool wasHeld = m_held_keys.at(idx);
        m_held_keys.at(idx) = false;
        if (wasHeld) {
            m_released_keys.at(idx) = true;
        }
        return;
    }

    // Do not start new gameplay input while ImGui owns the keyboard.
    if (ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard) {
        return;
    }

    if (action == GLFW_PRESS) {
        const bool wasHeld = m_held_keys.at(idx);
        m_held_keys.at(idx) = true;
        if (!wasHeld) {
            m_pressed_keys.at(idx) = true;
        }
        m_last_key_pressed = key;
    }

    // GLFW_REPEAT needs no special handling because held state is latched on
    // GLFW_PRESS and survives across frames until GLFW_RELEASE.
}

void KeyBoard::processKeyboardInput(GLFWwindow *window, int key, int scancode, int action,
                                    int mods) {
    auto *currentWindow = static_cast<Window *>(glfwGetWindowUserPointer(window));
    if (currentWindow == nullptr) {
        KWARN("GLFW window user pointer is null in processKeyboardInput");
        return;
    }

    currentWindow->keyboard().onKeyEvents(key, scancode, action, mods);
}

void KeyBoard::endOfKeyboardInputFrame() noexcept {
    m_pressed_keys.fill(false);
    m_released_keys.fill(false);
    m_last_key_pressed = GLFW_KEY_UNKNOWN;
}
