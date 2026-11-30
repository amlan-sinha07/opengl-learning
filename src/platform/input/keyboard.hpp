#pragma once

#include <array>
#include <cstddef>
#include <utility>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class KeyBoard {
private:
    static constexpr std::size_t MAX_KEYS = GLFW_KEY_LAST + 1;

    int m_last_key_pressed{GLFW_KEY_UNKNOWN};
    std::array<bool, MAX_KEYS> m_held_keys{};
    std::array<bool, MAX_KEYS> m_pressed_keys{};
    std::array<bool, MAX_KEYS> m_released_keys{};

    [[nodiscard]] static constexpr auto isKeyValid(int key) noexcept -> bool {
        return key >= 0 && std::cmp_less(key, MAX_KEYS);
    }

public:
    KeyBoard() = default;
    ~KeyBoard() = default;

    KeyBoard(const KeyBoard &) = delete;
    auto operator=(const KeyBoard &) -> KeyBoard & = delete;
    KeyBoard(KeyBoard &&) noexcept = default;
    auto operator=(KeyBoard &&) noexcept -> KeyBoard & = default;

    // True only on the frame the key transitioned to down.
    [[nodiscard]] auto keyIsPressed(int key) const noexcept -> bool;

    // True only on the frame the key transitioned to up.
    [[nodiscard]] auto keyIsReleased(int key) const noexcept -> bool;

    // True for every frame the key is physically held down.
    [[nodiscard]] auto keyIsUp(int key) const noexcept -> bool;
    [[nodiscard]] auto keyIsDown(int key) const noexcept -> bool;

    [[nodiscard]] auto getLastKeyPressed() const noexcept -> int;

    auto onKeyEvents(int key, int scancode, int action, int mods) noexcept -> void;

    static void processKeyboardInput(GLFWwindow *window, int key, int scancode, int action,
                                     int mods);

    // Clears one-frame edge events. Held state survives until a real release.
    void endOfKeyboardInputFrame() noexcept;
};
