#include "menu.h"
#include "game.h"
#include "raylib.h"
#include "assets.h"
#include<fstream>
#include <string>
#include <iostream>


typedef enum {
    TELA_MENU,
    TELA_JOGO,
    TELA_REGRAS,
    TELA_RANKING,
    TELA_CREDITOS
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

void carregarMenu() {
    const int largura = 800;
    const int altura = 600;
    InitWindow(largura, altura, "MAEL - O Despertar");
    SetExitKey(KEY_NULL);   // ESC não fecha a janela; o jogo usa ESC para voltar ao menu
    SetTargetFPS(60);

    GameAssets assets{};
    if (!loadGameAssets(assets)) {
        std::cerr << "Erro ao carregar as texturas!" << std::endl;
        CloseWindow();
        return;
    }
    std::cout << "Floor: " << assets.tower.width << "x" << assets.floor.height << std::endl; //DEBUG

    EstadoTela telaAtual = TELA_MENU;
    bool sair = false;

    Rectangle btnJogar    = { 250, 180, 300, 55 };
    Rectangle btnRegras   = { 250, 240, 300, 55 };
    Rectangle btnRanking  = { 250, 300, 300, 55 };
    Rectangle btnCreditos = { 250, 360, 300, 55 };
    Rectangle btnSair     = { 250, 420, 300, 55 };
    Rectangle btnVoltar   = { 40, 510, 160, 45 };

    while (!WindowShouldClose() && !sair) {

        // O jogo roda FORA do bloco de desenho do menu e devolve o controle ao terminar
        if (telaAtual == TELA_JOGO) {
            runGame(assets);
            telaAtual = TELA_MENU;
            continue;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (telaAtual) {
            case TELA_MENU: {
                DrawText("MAEL", 260, 120, 50, BLACK);

                if (BotaoClicado(btnJogar, "JOGAR", 24))       telaAtual = TELA_JOGO;
                if (BotaoClicado(btnRegras, "REGRAS", 24))   telaAtual = TELA_REGRAS;
                if (BotaoClicado(btnRanking, "RANKING", 24))   telaAtual = TELA_RANKING;
                if (BotaoClicado(btnCreditos, "CREDITOS", 24)) telaAtual = TELA_CREDITOS;
                if (BotaoClicado(btnSair, "SAIR", 24))         sair = true;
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
    unloadGameAssets(assets);
    CloseWindow();
}
