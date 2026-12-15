#ifndef MENU_THEME_H
#define MENU_THEME_H

#include "raylib.h"

namespace MenuTheme {

    inline constexpr int MENU_WIDTH = 800;
    inline constexpr int MENU_HEIGHT = 600;

    inline constexpr Color BUTTON_COLOR = {
        188, 100, 132, 255
    };

    inline constexpr Color BUTTON_HOVER_COLOR = {
        140, 36, 76, 255
    };

    inline constexpr int BACKGROUND_BLUR = 10;

    inline constexpr Color SECONDARY_OVERLAY_COLOR = {
        0, 0, 0, 140
    };

    inline constexpr const char* BACKGROUND_PATH =
        "assets/menu/menu_background.png";

}

#endif
