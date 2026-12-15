#include "menu.h"
#include "game.h"
#include "statistics.h"
#include "raylib.h"
#include "assets.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

typedef enum {
    TELA_MENU,
    TELA_JOGO,
    TELA_REGRAS,
    TELA_RANKING,
    TELA_CREDITOS,
    TELA_IDENTIFICATION,
    TELA_STATISTICS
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

static void drawFittedText(const char* text, int x, int y,
                           int fontSize, int maxWidth, Color color) {
    while (fontSize > 1 && MeasureText(text, fontSize) > maxWidth) {
        fontSize--;
    }

    DrawText(text, x, y, fontSize, color);
}

static void drawPageNavigation(std::size_t& page,
                               std::size_t recordCount,
                               std::size_t pageSize) {
    if (recordCount == 0) {
        return;
    }

    const std::size_t totalPages =
        (recordCount - 1) / pageSize + 1;

    Rectangle previousButton = { 230, 510, 130, 45 };
    Rectangle nextButton     = { 590, 510, 130, 45 };

    if (page > 0 &&
        BotaoClicado(previousButton, "ANTERIOR", 16)) {
        page--;
    }

    if (page + 1 < totalPages &&
        BotaoClicado(nextButton, "PRÓXIMA", 16)) {
        page++;
    }

    DrawText(
        TextFormat("Página %d / %d",
                   static_cast<int>(page + 1),
                   static_cast<int>(totalPages)),
        380, 525, 18, DARKGRAY
    );
}

static void drawStatisticsRecord(const Statistics& player, int y) {
    drawFittedText(player.name, 40, y, 22, 720, BLACK);

    drawFittedText(
        TextFormat(
            "Partidas: %d | Vitorias: %d | Derrotas: %d",
            player.gamesPlayed,
            player.wins,
            player.losses
        ),
        40, y + 25, 18, 720, DARKGRAY
    );

    drawFittedText(
        TextFormat(
            "Maior pontuacao: %d | Fases concluidas: %d",
            player.highestScore,
            player.completedLevels
        ),
        40, y + 45, 18, 720, DARKGRAY
    );
}

static void drawStatisticsError(StatisticsStatus status) {
    if (status == StatisticsStatus::NotFound) {
        DrawText("Jogador nao encontrado.", 40, 190, 20, RED);
    }

    else if (status == StatisticsStatus::InvalidName) {
        DrawText("Informe um nome valido.", 40, 190, 20, RED);
    }

    else if (status != StatisticsStatus::Success) {
        DrawText(
            "Erro ao acessar o arquivo de estatisticas.",
            40, 190, 20, RED
        );
    }
}

static bool loadRules(std::vector<std::string>& rulesLines) {
    rulesLines.clear();

    std::ifstream file("data/regras.txt");

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        rulesLines.push_back(line);
    }

    return file.eof() && !file.bad();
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

    std::string playerName;
    std::string identificationError;
    std::string menuError;
    std::string matchMessage;

    std::string searchName;
    std::vector<Statistics> displayedPlayers;
    StatisticsStatus recordsStatus = StatisticsStatus::Success;
    std::size_t currentPage = 0;

    std::vector<std::string> rulesLines;
    const bool rulesLoaded = loadRules(rulesLines);

    constexpr std::size_t STATISTICS_PAGE_SIZE = 4;
    constexpr std::size_t RANKING_PAGE_SIZE = 7;
    constexpr std::size_t RULES_PAGE_SIZE = 13;

    Rectangle btnJogar      = { 250, 180, 300, 55 };
    Rectangle btnRegras     = { 250, 240, 300, 55 };
    Rectangle btnStatistics = { 250, 300, 300, 55 };
    Rectangle btnRanking    = { 250, 360, 300, 55 };
    Rectangle btnCreditos   = { 250, 420, 300, 55 };
    Rectangle btnSair       = { 250, 480, 300, 55 };
    Rectangle btnVoltar     = { 40, 510, 160, 45 };

    Rectangle nameBox     = { 80, 210, 640, 50 };
    Rectangle btnContinue = { 250, 320, 300, 55 };

    Rectangle searchBox   = { 40, 130, 420, 40 };
    Rectangle btnSearch   = { 480, 130, 130, 40 };
    Rectangle btnList     = { 630, 130, 130, 40 };

    Rectangle btnViewRanking = { 630, 55, 130, 40 };

    while (!WindowShouldClose() && !sair) {
        if (telaAtual == TELA_JOGO) {
            const GameResult result = runGame(assets);

            if (!WindowShouldClose()) {
                SetWindowSize(largura, altura);
            }

            if (result.outcome == GameOutcome::Error) {
                menuError = result.errorMessage
                    ? result.errorMessage
                    : "Erro ao executar a partida.";

                telaAtual = TELA_MENU;
                continue;
            }

            const bool won = result.outcome == GameOutcome::Victory;

            const StatisticsStatus updateStatus =
                updateStatistics(
                    playerName,
                    won,
                    result.score,
                    result.completedLevels
                );

            if (updateStatus != StatisticsStatus::Success) {
                menuError = "Erro ao registrar o resultado da partida.";

                std::cerr << menuError << std::endl;

                telaAtual = TELA_MENU;
                continue;
            }

            if (WindowShouldClose()) {
                sair = true;
                continue;
            }

            const char* outcomeText = "Interrompida (derrota)";

            if (result.outcome == GameOutcome::Victory) {
                outcomeText = "Vitoria";
            }
            else if (result.outcome == GameOutcome::Defeat) {
                outcomeText = "Derrota";
            }

            matchMessage = TextFormat(
                "Ultima partida: %s | Pontos: %d | Fases: %d",
                outcomeText,
                result.score,
                result.completedLevels
            );

            searchName = playerName;
            currentPage = 0;
            displayedPlayers.clear();

            Statistics player{};

            recordsStatus = findPlayer(playerName, player);

            if (recordsStatus == StatisticsStatus::Success) {
                displayedPlayers.push_back(player);
            }

            telaAtual = TELA_STATISTICS;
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
                    menuError.clear();
                    matchMessage.clear();
                    telaAtual = TELA_IDENTIFICATION;
                }

                if (BotaoClicado(btnRegras, "REGRAS", 24)) {
                    currentPage = 0;
                    telaAtual = TELA_REGRAS;
                }

                if (BotaoClicado(btnStatistics, "ESTATÍSTICAS", 24)) {
                    searchName.clear();
                    matchMessage.clear();
                    currentPage = 0;
                    recordsStatus = listPlayers(displayedPlayers);
                    telaAtual = TELA_STATISTICS;
                }

                if (BotaoClicado(btnRanking, "RANKING", 24)) {
                    currentPage = 0;
                    recordsStatus = getRanking(displayedPlayers);
                    telaAtual = TELA_RANKING;
                }

                if (BotaoClicado(btnCreditos, "CRÉDITOS", 24)) telaAtual = TELA_CREDITOS;
                if (BotaoClicado(btnSair, "SAIR", 24))         sair = true;

                if (!menuError.empty()) {
                    drawFittedText(
                        menuError.c_str(),
                        40, 555, 20, 720, RED
                    );
                }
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

                if (!rulesLoaded) {
                    DrawText(
                        "Erro ao ler o arquivo de regras.",
                        150, 190, 22, RED
                    );
                }

                else if (rulesLines.empty()) {
                    DrawText(
                        "O arquivo de regras está vazio.",
                        150, 190, 22, RED
                    );
                }

                else {
                    const std::size_t first =
                        currentPage * RULES_PAGE_SIZE;

                    int y = 145;

                    for (std::size_t i = first;
                         i < rulesLines.size() &&
                         i < first + RULES_PAGE_SIZE;
                         i++) {

                        drawFittedText(
                            rulesLines[i].c_str(),
                            50, y, 20, 700, BLACK
                        );

                        y += 27;
                    }

                    drawPageNavigation(
                        currentPage,
                        rulesLines.size(),
                        RULES_PAGE_SIZE
                    );
                }

                if (BotaoClicado(btnVoltar, "VOLTAR", 20)) telaAtual = TELA_MENU;
            } break;

            case TELA_STATISTICS: {
                DrawText("ESTATÍSTICAS", 280, 55, 32, DARKBLUE);
                DrawText("Buscar jogador pelo nome:", 40, 100, 20, BLACK);

                updateNameInput(searchName);

                DrawRectangleRec(searchBox, WHITE);
                DrawRectangleLinesEx(searchBox, 2.0f, GRAY);

                drawFittedText(
                    searchName.c_str(),
                    50, 140, 20, 400, BLACK
                );

                bool searchClicked =
                    BotaoClicado(btnSearch, "BUSCAR", 20);

                bool listClicked =
                    BotaoClicado(btnList, "LISTAR", 20);

                if (searchClicked || IsKeyPressed(KEY_ENTER)) {
                    Statistics player{};

                    currentPage = 0;
                    displayedPlayers.clear();

                    recordsStatus = findPlayer(searchName, player);

                    if (recordsStatus == StatisticsStatus::Success) {
                        displayedPlayers.push_back(player);
                    }
                }

                else if (listClicked) {
                    searchName.clear();
                    currentPage = 0;
                    recordsStatus = listPlayers(displayedPlayers);
                }

                if (recordsStatus != StatisticsStatus::Success) {
                    drawStatisticsError(recordsStatus);
                }

                else if (displayedPlayers.empty()) {
                    DrawText(
                        "Nenhum jogador cadastrado.",
                        40, 190, 20, DARKGRAY
                    );
                }

                else {
                    const std::size_t first =
                        currentPage * STATISTICS_PAGE_SIZE;

                    int y = 190;

                    for (std::size_t i = first;
                         i < displayedPlayers.size() &&
                         i < first + STATISTICS_PAGE_SIZE;
                         i++) {

                        drawStatisticsRecord(displayedPlayers[i], y);

                        y += 80;
                    }

                    drawPageNavigation(
                        currentPage,
                        displayedPlayers.size(),
                        STATISTICS_PAGE_SIZE
                    );
                }

                if (!matchMessage.empty()) {
                    drawFittedText(
                        matchMessage.c_str(),
                        40, 570, 18, 720, DARKGREEN
                    );

                    if (BotaoClicado(btnViewRanking, "RANKING", 18)) {
                        currentPage = 0;
                        recordsStatus = getRanking(displayedPlayers);
                        telaAtual = TELA_RANKING;
                    }
                }

                if (BotaoClicado(btnVoltar, "VOLTAR", 20)) {
                    telaAtual = TELA_MENU;
                }
            } break;

            case TELA_RANKING: {
                DrawText("RANKING", 320, 90, 32, DARKGREEN);

                if (recordsStatus != StatisticsStatus::Success) {
                    drawStatisticsError(recordsStatus);
                }

                else if (displayedPlayers.empty()) {
                    DrawText(
                        "Nenhum jogador cadastrado.",
                        40, 190, 20, DARKGRAY
                    );
                }

                else {
                    const std::size_t first =
                        currentPage * RANKING_PAGE_SIZE;

                    int y = 160;

                    for (std::size_t i = first;
                         i < displayedPlayers.size() &&
                         i < first + RANKING_PAGE_SIZE;
                         i++) {

                        const Statistics& player = displayedPlayers[i];

                        DrawText(
                            TextFormat("%d.", static_cast<int>(i + 1)),
                            40, y, 22, BLACK
                        );

                        drawFittedText(
                            player.name,
                            100, y, 22, 460, BLACK
                        );

                        DrawText(
                            TextFormat("%d pts", player.highestScore),
                            590, y, 20, BLACK
                        );

                        y += 45;
                    }

                    drawPageNavigation(
                        currentPage,
                        displayedPlayers.size(),
                        RANKING_PAGE_SIZE
                    );
                }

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
