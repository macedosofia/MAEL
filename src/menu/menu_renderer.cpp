#include "menu/menu_renderer.h"
#include "menu/menu_theme.h"

#include <algorithm>
#include <iostream>

using namespace MenuTheme;

MenuRenderer::~MenuRenderer() {
    if (backgroundLoaded_) {
        UnloadTexture(menuBackground_);
    }

    if (blurredBackgroundLoaded_) {
        UnloadTexture(blurredBackground_);
    }

    if (IsRenderTextureValid(menuTarget_)) {
        UnloadRenderTexture(menuTarget_);
    }
}

bool MenuRenderer::initialize() {
    if (IsRenderTextureValid(menuTarget_)) {
        return true;
    }

    menuTarget_ = LoadRenderTexture(
        MENU_WIDTH,
        MENU_HEIGHT
    );

    if (!IsRenderTextureValid(menuTarget_)) {
        std::cerr << "Erro ao criar a textura do menu!"
                  << std::endl;

        return false;
    }

    SetTextureFilter(
        menuTarget_.texture,
        TEXTURE_FILTER_BILINEAR
    );

    loadBackgrounds();

    return true;
}

void MenuRenderer::loadBackgrounds() {
    Image backgroundImage = LoadImage(BACKGROUND_PATH);

    if (IsImageValid(backgroundImage)) {
        menuBackground_ =
            LoadTextureFromImage(backgroundImage);

        ImageBlurGaussian(
            &backgroundImage,
            BACKGROUND_BLUR
        );

        blurredBackground_ =
            LoadTextureFromImage(backgroundImage);

        UnloadImage(backgroundImage);
    }

    backgroundLoaded_ =
        IsTextureValid(menuBackground_);

    blurredBackgroundLoaded_ =
        IsTextureValid(blurredBackground_);

    if (backgroundLoaded_) {
        SetTextureFilter(
            menuBackground_,
            TEXTURE_FILTER_BILINEAR
        );
    }
    else {
        std::cerr << "Erro ao carregar a imagem de fundo do menu!"
                  << std::endl;
    }

    if (blurredBackgroundLoaded_) {
        SetTextureFilter(
            blurredBackground_,
            TEXTURE_FILTER_BILINEAR
        );
    }
    else {
        std::cerr << "Erro ao carregar a imagem de fundo desfocada!"
                  << std::endl;
    }
}

bool MenuRenderer::hasSecondaryBackground() const {
    return blurredBackgroundLoaded_ || backgroundLoaded_;
}

Rectangle MenuRenderer::getMenuViewport() const {
    const float screenWidth = GetScreenWidth();
    const float screenHeight = GetScreenHeight();

    const float scale = std::min(
        screenWidth / MENU_WIDTH,
        screenHeight / MENU_HEIGHT
    );

    const float width = MENU_WIDTH * scale;
    const float height = MENU_HEIGHT * scale;

    return {
        (screenWidth - width) / 2.0f,
        (screenHeight - height) / 2.0f,
        width,
        height
    };
}

Vector2 MenuRenderer::getMenuMousePosition() const {
    const Vector2 mouse = GetMousePosition();
    const Rectangle viewport = getMenuViewport();

    if (viewport.width <= 0 || viewport.height <= 0) {
        return {-1.0f, -1.0f};
    }

    return {
        (mouse.x - viewport.x) * MENU_WIDTH / viewport.width,
        (mouse.y - viewport.y) * MENU_HEIGHT / viewport.height
    };
}

void MenuRenderer::drawMenuBackground(
    const Texture2D& background
) const {
    const float screenWidth = GetScreenWidth();
    const float screenHeight = GetScreenHeight();

    const float scale = std::max(
        screenWidth / background.width,
        screenHeight / background.height
    );

    if (scale <= 0.0f) {
        return;
    }

    const float sourceWidth = screenWidth / scale;
    const float sourceHeight = screenHeight / scale;

    const Rectangle source = {
        (background.width - sourceWidth) / 2.0f,
        (background.height - sourceHeight) / 2.0f,
        sourceWidth,
        sourceHeight
    };

    const Rectangle destination = {
        0.0f,
        0.0f,
        screenWidth,
        screenHeight
    };

    DrawTexturePro(
        background,
        source,
        destination,
        {0.0f, 0.0f},
        0.0f,
        WHITE
    );
}

void MenuRenderer::beginFrame(bool secondaryScreen) {
    showBackground_ =
        !secondaryScreen && backgroundLoaded_;

    showBlurredBackground_ =
        secondaryScreen && hasSecondaryBackground();

    BeginTextureMode(menuTarget_);

    ClearBackground(
        showBackground_ || showBlurredBackground_
            ? BLANK
            : RAYWHITE
    );
}

void MenuRenderer::endFrame() const {
    EndTextureMode();

    BeginDrawing();

    ClearBackground(RAYWHITE);

    if (showBackground_) {
        drawMenuBackground(menuBackground_);
    }
    else if (showBlurredBackground_) {
        drawMenuBackground(
            blurredBackgroundLoaded_
                ? blurredBackground_
                : menuBackground_
        );

        DrawRectangle(
            0,
            0,
            GetScreenWidth(),
            GetScreenHeight(),
            SECONDARY_OVERLAY_COLOR
        );
    }

    DrawTexturePro(
        menuTarget_.texture,
        {
            0.0f,
            0.0f,
            static_cast<float>(MENU_WIDTH),
            -static_cast<float>(MENU_HEIGHT)
        },
        getMenuViewport(),
        {0.0f, 0.0f},
        0.0f,
        WHITE
    );

    EndDrawing();
}

bool MenuRenderer::BotaoClicado(
    Rectangle area,
    const char* texto,
    int tamanhoFonte
) const {
    const Vector2 mouse = getMenuMousePosition();

    const bool hover =
        CheckCollisionPointRec(mouse, area);

    const bool clicado =
        hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    DrawRectangleRec(
        area,
        hover ? BUTTON_HOVER_COLOR : BUTTON_COLOR
    );

    DrawRectangleLinesEx(area, 2.0f, BLACK);

    const int larguraTexto =
        MeasureText(texto, tamanhoFonte);

    const int posX = static_cast<int>(
        area.x + (area.width - larguraTexto) / 2.0f
    );

    const int posY = static_cast<int>(
        area.y + (area.height - tamanhoFonte) / 2.0f
    );

    DrawText(
        texto,
        posX,
        posY,
        tamanhoFonte,
        hover ? WHITE : BLACK
    );

    return clicado;
}

void MenuRenderer::drawFittedText(
    const char* text,
    int x,
    int y,
    int fontSize,
    int maxWidth,
    Color color
) const {
    while (fontSize > 1 &&
           MeasureText(text, fontSize) > maxWidth) {
        fontSize--;
    }

    DrawText(text, x, y, fontSize, color);
}

void MenuRenderer::drawCenteredText(
    const char* text,
    int y,
    int fontSize,
    Color color
) const {
    const int textWidth =
        MeasureText(text, fontSize);

    const int x =
        (MENU_WIDTH - textWidth) / 2;

    DrawText(text, x, y, fontSize, color);
}

void MenuRenderer::drawPageNavigation(
    std::size_t& page,
    std::size_t recordCount,
    std::size_t pageSize,
    Color textColor
) const {
    if (recordCount == 0) {
        return;
    }

    const std::size_t totalPages =
        (recordCount - 1) / pageSize + 1;

    const Rectangle previousButton = {
        230, 510, 130, 45
    };

    const Rectangle nextButton = {
        590, 510, 130, 45
    };

    if (page > 0 &&
        BotaoClicado(previousButton, "ANTERIOR", 16)) {
        page--;
    }

    if (page + 1 < totalPages &&
        BotaoClicado(nextButton, "PRÓXIMA", 16)) {
        page++;
    }

    DrawText(
        TextFormat(
            "Página %d / %d",
            static_cast<int>(page + 1),
            static_cast<int>(totalPages)
        ),
        380,
        525,
        18,
        textColor
    );
}
