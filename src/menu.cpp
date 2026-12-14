#include "menu.h"
#include "game.h"
#include "statistics.h"
#include "raylib.h"

#include <fstream>
#include <string>

typedef enum {
    TELA_MENU,
    TELA_JOGO,
    TELA_REGRAS,
    TELA_RANKING,
    TELA_CREDITOS,
    TELA_IDENTIFICATION
} EstadoTela;

static bool BotaoClicado(Rectangle area, const char* texto, int tamanhoFonte) {
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, area);
    bool clicado = hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    DrawRectangleRec(area, hover ? DARKGRAY : LIGHTGRAY);
    DrawRectangleLinesEx(area, 2.0f, hover ? BLACK : GRAY);

    int larguraTexto = MeasureText(texto, tamanhoFonte);
    int posX = (int)(area.x + (area.width - larguraTexto) / 2.0f);
    int posY = (int)(area.y + (area.height - tamanhoFonte) / 2.0f);
    DrawText(texto, posX, posY, tamanhoFonte, hover ? WHITE : BLACK);

    return clicado;
}

static void updateNameInput(std::string& name) {
    constexpr std::size_t MAX_NAME_LENGTH = sizeof(Statistics::name) - 1;

    int codepoint = GetCharPressed();

    while (codepoint > 0) {
        if (codepoint >= 32 && codepoint != 127) {
            int byteCount = 0;

            const char* character =
                CodepointToUTF8(codepoint, &byteCount);

            if (name.size() + byteCount <= MAX_NAME_LENGTH) {
                name.append(character, byteCount);
            }
        }

        codepoint = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !name.empty()) {
        std::size_t last = name.size() - 1;

        while (last > 0 &&
               (static_cast<unsigned char>(name[last]) & 0xC0) == 0x80) {
            last--;
        }

        name.erase(last);
    }
}

void carregarMenu() {
    const int largura = 800;
    const int altura = 600;
    InitWindow(largura, altura, "MAEL - O Despertar");
    SetExitKey(KEY_NULL);   // ESC não fecha a janela; o jogo usa ESC para voltar ao menu
    SetTargetFPS(60);

    EstadoTela telaAtual = TELA_MENU;
    bool sair = false;

    std::string playerName;
    std::string identificationError;

    Rectangle btnJogar    = { 250, 180, 300, 55 };
    Rectangle btnRegras   = { 250, 240, 300, 55 };
    Rectangle btnRanking  = { 250, 300, 300, 55 };
    Rectangle btnCreditos = { 250, 360, 300, 55 };
    Rectangle btnSair     = { 250, 420, 300, 55 };
    Rectangle btnVoltar   = { 40, 510, 160, 45 };

    Rectangle nameBox     = { 80, 210, 640, 50 };
    Rectangle btnContinue = { 250, 320, 300, 55 };

    while (!WindowShouldClose() && !sair) {

        // O jogo roda FORA do bloco de desenho do menu e devolve o controle ao terminar
        if (telaAtual == TELA_JOGO) {
            runGame();
            telaAtual = TELA_MENU;
            continue;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (telaAtual) {
            case TELA_MENU: {
                DrawText("MAEL", 260, 120, 50, BLACK);

                if (BotaoClicado(btnJogar, "JOGAR", 24)) {
                    playerName.clear();
                    identificationError.clear();
                    telaAtual = TELA_IDENTIFICATION;
                }

                if (BotaoClicado(btnRegras, "REGRAS", 24))   telaAtual = TELA_REGRAS;
                if (BotaoClicado(btnRanking, "RANKING", 24))   telaAtual = TELA_RANKING;
                if (BotaoClicado(btnCreditos, "CREDITOS", 24)) telaAtual = TELA_CREDITOS;
                if (BotaoClicado(btnSair, "SAIR", 24))         sair = true;
            } break;

            case TELA_IDENTIFICATION: {
                DrawText("IDENTIFICAR JOGADOR", 190, 90, 32, DARKBLUE);
                DrawText("Informe seu nome:", 80, 170, 22, BLACK);

                updateNameInput(playerName);

                DrawRectangleRec(nameBox, WHITE);
                DrawRectangleLinesEx(nameBox, 2.0f, GRAY);

                BeginScissorMode(
                    static_cast<int>(nameBox.x + 10),
                    static_cast<int>(nameBox.y + 2),
                    static_cast<int>(nameBox.width - 20),
                    static_cast<int>(nameBox.height - 4)
                );

                DrawText(
                    playerName.c_str(),
                    static_cast<int>(nameBox.x + 10),
                    static_cast<int>(nameBox.y + 15),
                    20,
                    BLACK
                );

                EndScissorMode();

                DrawText(
                    "Um novo jogador sera cadastrado automaticamente.",
                    80, 280, 18, DARKGRAY
                );

                bool continueClicked =
                    BotaoClicado(btnContinue, "CONTINUAR", 24);

                bool backClicked =
                    BotaoClicado(btnVoltar, "VOLTAR", 20);

                if (backClicked || IsKeyPressed(KEY_ESCAPE)) {
                    telaAtual = TELA_MENU;
                }

                else if (continueClicked || IsKeyPressed(KEY_ENTER)) {
                    Statistics player{};

                    StatisticsStatus status =
                        findPlayer(playerName, player);

                    if (status == StatisticsStatus::Success) {
                        playerName = player.name;
                    }

                    else if (status == StatisticsStatus::NotFound) {
                        status = registerPlayer(playerName);
                    }

                    if (status == StatisticsStatus::Success ||
                        status == StatisticsStatus::AlreadyExists) {

                        identificationError.clear();
                        telaAtual = TELA_JOGO;
                    }

                    else if (status == StatisticsStatus::InvalidName) {
                        identificationError = "Informe um nome valido.";
                    }

                    else {
                        identificationError =
                            "Erro ao acessar o arquivo de estatisticas.";
                    }
                }

                if (!identificationError.empty()) {
                    DrawText(
                        identificationError.c_str(),
                        80, 410, 20, RED
                    );
                }
            } break;

            case TELA_REGRAS: {
                DrawText("REGRAS", 320, 90, 32, DARKBLUE);

                std::ifstream regras("data/regras.txt");
                if (!regras.is_open()) {
                    DrawText("ARQUIVO DE REGRAS NAO ENCONTRADO.", 150, 190, 22, RED);
                }

                else {
                    std::string linha;
                    int y = 160;

                    while (std::getline(regras, linha)) {
                        if (!linha.empty() && linha.back() == '\r') {
                            linha.pop_back();
                        }

                        if (linha.empty()) {
                            y += 15;
                        }

                        else {
                            DrawText(linha.c_str(), 50, y, 20, BLACK);
                            y += 32;
                        }
                    }
                }

                if (BotaoClicado(btnVoltar, "VOLTAR", 20)) telaAtual = TELA_MENU;
                    break;

            }

            case TELA_RANKING: {
                DrawText("RANKING", 320, 90, 32, DARKGREEN);
                DrawText("1. Jogador A - 1500 pts", 250, 190, 22, BLACK);
                DrawText("2. Jogador B - 1200 pts", 250, 230, 22, BLACK);
                DrawText("3. Jogador C -  900 pts", 250, 270, 22, BLACK);

                if (BotaoClicado(btnVoltar, "VOLTAR", 20)) telaAtual = TELA_MENU;
            } break;

            case TELA_CREDITOS: {
                DrawText("CREDITOS", 310, 90, 32, MAROON);
                DrawText("Criadores do jogo:", 250, 190, 22, BLACK);
                DrawText("- SOFIA MACEDO", 270, 230, 20, DARKGRAY);
                DrawText("- DIMITRI FRANCO", 270, 265, 20, DARKGRAY);
                DrawText("- GUILHERME RAMIRO", 270, 295, 20, DARKGRAY);

                if (BotaoClicado(btnVoltar, "VOLTAR", 20)) telaAtual = TELA_MENU;
            } break;

            case TELA_JOGO:
                break; // tratado no início do loop
        }

        EndDrawing();
    }

    CloseWindow();
}
