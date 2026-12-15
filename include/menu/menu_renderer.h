#ifndef MENU_RENDERER_H
#define MENU_RENDERER_H

#include "raylib.h"

#include <cstddef>

class MenuRenderer {
public:
    MenuRenderer() = default;
    ~MenuRenderer();

    MenuRenderer(const MenuRenderer&) = delete;
    MenuRenderer& operator=(const MenuRenderer&) = delete;

    bool initialize();

    bool hasSecondaryBackground() const;

    void beginFrame(bool secondaryScreen);
    void endFrame() const;

    bool BotaoClicado(
        Rectangle area,
        const char* texto,
        int tamanhoFonte
    ) const;

    void drawFittedText(
        const char* text,
        int x,
        int y,
        int fontSize,
        int maxWidth,
        Color color
    ) const;

    void drawCenteredText(
        const char* text,
        int y,
        int fontSize,
        Color color
    ) const;

    void drawPageNavigation(
        std::size_t& page,
        std::size_t recordCount,
        std::size_t pageSize,
        Color textColor = DARKGRAY
    ) const;

private:
    RenderTexture2D menuTarget_{};

    Texture2D menuBackground_{};
    Texture2D blurredBackground_{};

    bool backgroundLoaded_ = false;
    bool blurredBackgroundLoaded_ = false;

    bool showBackground_ = false;
    bool showBlurredBackground_ = false;

    void loadBackgrounds();

    Rectangle getMenuViewport() const;
    Vector2 getMenuMousePosition() const;

    void drawMenuBackground(
        const Texture2D& background
    ) const;
};

#endif
