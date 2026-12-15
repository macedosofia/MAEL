#include "menu.h"
#include "game.h"
#include "statistics.h"
#include "raylib.h"
#include "assets.h"
#include "menu/menu_renderer.h"
#include "menu/menu_theme.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace MenuTheme;

typedef enum {
    TELA_MENU,
    TELA_JOGO,
    TELA_REGRAS,
    TELA_RANKING,
    TELA_CREDITOS,
    TELA_IDENTIFICATION,
    TELA_STATISTICS
} EstadoTela;

static void updateNameInput(std::string& name) {
    constexpr std::size_t MAX_NAME_LENGTH =
        sizeof(Statistics::name) - 1;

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

static void drawStatisticsRecord(
    const MenuRenderer& renderer,
    const Statistics& player,
    int y,
    Color textColor,
    Color secondaryTextColor
) {
    renderer.drawFittedText(
        player.name,
        40, y, 22, 720, textColor
    );

    renderer.drawFittedText(
        TextFormat(
            "Partidas: %d | Vitorias: %d | Derrotas: %d",
            player.gamesPlayed,
            player.wins,
            player.losses
        ),
        40, y + 25, 18, 720, secondaryTextColor
    );

    renderer.drawFittedText(
        TextFormat(
            "Maior pontuacao: %d | Fases concluidas: %d",
            player.highestScore,
            player.completedLevels
        ),
        40, y + 45, 18, 720, secondaryTextColor
    );
}

static void drawStatisticsError(StatisticsStatus status) {
    if (status == StatisticsStatus::NotFound) {
        DrawText(
            "Jogador nao encontrado.",
            40, 190, 20, RED
        );
    }

    else if (status == StatisticsStatus::InvalidName) {
        DrawText(
            "Informe um nome valido.",
            40, 190, 20, RED
        );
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

static void runMenu(const GameAssets& assets) {
    MenuRenderer renderer;

    if (!renderer.initialize()) {
        return;
    }

    SetWindowState(FLAG_BORDERLESS_WINDOWED_MODE);

    EstadoTela telaAtual = TELA_MENU;
    bool sair = false;

    std::string playerName;
    std::string identificationError;
    std::string menuError;
    std::string matchMessage;

    std::string searchName;

    std::vector<Statistics> displayedPlayers;

    StatisticsStatus recordsStatus =
        StatisticsStatus::Success;

    std::size_t currentPage = 0;

    std::vector<std::string> rulesLines;
    const bool rulesLoaded = loadRules(rulesLines);

    constexpr std::size_t STATISTICS_PAGE_SIZE = 4;
    constexpr std::size_t RANKING_PAGE_SIZE = 7;
    constexpr std::size_t RULES_PAGE_SIZE = 13;

    const Rectangle btnJogar      = {250, 180, 300, 55};
    const Rectangle btnRegras     = {250, 240, 300, 55};
    const Rectangle btnStatistics = {250, 300, 300, 55};
    const Rectangle btnRanking    = {250, 360, 300, 55};
    const Rectangle btnCreditos   = {250, 420, 300, 55};
    const Rectangle btnSair       = {250, 480, 300, 55};
    const Rectangle btnVoltar     = {40, 510, 160, 45};

    const Rectangle nameBox     = {80, 210, 640, 50};
    const Rectangle btnContinue = {250, 320, 300, 55};

    const Rectangle searchBox = {40, 130, 420, 40};
    const Rectangle btnSearch = {480, 130, 130, 40};
    const Rectangle btnList   = {630, 130, 130, 40};

    const Rectangle btnViewRanking = {630, 55, 130, 40};

    while (!WindowShouldClose() && !sair) {
        if (telaAtual == TELA_JOGO) {
            ClearWindowState(FLAG_BORDERLESS_WINDOWED_MODE);

            const GameResult result = runGame(assets);

            if (!WindowShouldClose()) {
                SetWindowSize(MENU_WIDTH, MENU_HEIGHT);
                SetWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
            }

            if (result.outcome == GameOutcome::Error) {
                menuError = result.errorMessage
                    ? result.errorMessage
                    : "Erro ao executar a partida.";

                telaAtual = TELA_MENU;
                continue;
            }

            const bool won =
                result.outcome == GameOutcome::Victory;

            const StatisticsStatus updateStatus =
                updateStatistics(
                    playerName,
                    won,
                    result.score,
                    result.completedLevels
                );

            if (updateStatus != StatisticsStatus::Success) {
                menuError =
                    "Erro ao registrar o resultado da partida.";

                std::cerr << menuError << std::endl;

                telaAtual = TELA_MENU;
                continue;
            }

            if (WindowShouldClose()) {
                sair = true;
                continue;
            }

            const char* outcomeText =
                "Interrompida (derrota)";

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

            recordsStatus =
                findPlayer(playerName, player);

            if (recordsStatus == StatisticsStatus::Success) {
                displayedPlayers.push_back(player);
            }

            telaAtual = TELA_STATISTICS;
            continue;
        }

        const bool isSecondaryScreen =
            telaAtual == TELA_REGRAS ||
            telaAtual == TELA_STATISTICS ||
            telaAtual == TELA_RANKING ||
            telaAtual == TELA_CREDITOS ||
            telaAtual == TELA_IDENTIFICATION;

        const bool showBlurredBackground =
            isSecondaryScreen &&
            renderer.hasSecondaryBackground();

        const Color textColor =
            showBlurredBackground ? WHITE : BLACK;

        const Color secondaryTextColor =
            showBlurredBackground ? WHITE : DARKGRAY;

        renderer.beginFrame(isSecondaryScreen);

        switch (telaAtual) {
            case TELA_MENU: {
                if (renderer.BotaoClicado(btnJogar, "JOGAR", 24)) {
                    playerName.clear();
                    identificationError.clear();
                    menuError.clear();
                    matchMessage.clear();

                    telaAtual = TELA_IDENTIFICATION;
                }

                if (renderer.BotaoClicado(btnRegras, "REGRAS", 24)) {
                    currentPage = 0;
                    telaAtual = TELA_REGRAS;
                }

                if (renderer.BotaoClicado(btnStatistics, "ESTATÍSTICAS", 24)) {
                    searchName.clear();
                    matchMessage.clear();

                    currentPage = 0;

                    recordsStatus =
                        listPlayers(displayedPlayers);

                    telaAtual = TELA_STATISTICS;
                }

                if (renderer.BotaoClicado(btnRanking, "RANKING", 24)) {
                    currentPage = 0;

                    recordsStatus =
                        getRanking(displayedPlayers);

                    telaAtual = TELA_RANKING;
                }

                if (renderer.BotaoClicado(btnCreditos, "CRÉDITOS", 24)) {
                    telaAtual = TELA_CREDITOS;
                }

                if (renderer.BotaoClicado(btnSair, "SAIR", 24)) {
                    sair = true;
                }

                if (!menuError.empty()) {
                    renderer.drawFittedText(
                        menuError.c_str(),
                        40, 555, 20, 720, RED
                    );
                }
            } break;

            case TELA_IDENTIFICATION: {
                renderer.drawCenteredText(
                    "IDENTIFICAR JOGADOR",
                    90, 32, BUTTON_COLOR
                );

                DrawText(
                    "Informe seu nome:",
                    80, 170, 22, textColor
                );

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
                    80, 280, 18, secondaryTextColor
                );

                const bool continueClicked =
                    renderer.BotaoClicado(
                        btnContinue,
                        "CONTINUAR",
                        24
                    );

                const bool backClicked =
                    renderer.BotaoClicado(
                        btnVoltar,
                        "VOLTAR",
                        20
                    );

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
                        identificationError =
                            "Informe um nome valido.";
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
                DrawText(
                    "REGRAS",
                    320, 90, 32, BUTTON_COLOR
                );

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

                        renderer.drawFittedText(
                            rulesLines[i].c_str(),
                            50, y, 20, 700, textColor
                        );

                        y += 27;
                    }

                    renderer.drawPageNavigation(
                        currentPage,
                        rulesLines.size(),
                        RULES_PAGE_SIZE,
                        secondaryTextColor
                    );
                }

                if (renderer.BotaoClicado(btnVoltar, "VOLTAR", 20)) {
                    telaAtual = TELA_MENU;
                }
            } break;

            case TELA_STATISTICS: {
                DrawText(
                    "ESTATÍSTICAS",
                    280, 55, 32,
                    BUTTON_COLOR
                );

                DrawText(
                    "Buscar jogador pelo nome:",
                    40, 100, 20,
                    textColor
                );

                updateNameInput(searchName);

                DrawRectangleRec(searchBox, WHITE);
                DrawRectangleLinesEx(searchBox, 2.0f, GRAY);

                renderer.drawFittedText(
                    searchName.c_str(),
                    50, 140, 20, 400, BLACK
                );

                const bool searchClicked =
                    renderer.BotaoClicado(
                        btnSearch,
                        "BUSCAR",
                        20
                    );

                const bool listClicked =
                    renderer.BotaoClicado(
                        btnList,
                        "LISTAR",
                        20
                    );

                if (searchClicked || IsKeyPressed(KEY_ENTER)) {
                    Statistics player{};

                    currentPage = 0;
                    displayedPlayers.clear();

                    recordsStatus =
                        findPlayer(searchName, player);

                    if (recordsStatus == StatisticsStatus::Success) {
                        displayedPlayers.push_back(player);
                    }
                }

                else if (listClicked) {
                    searchName.clear();
                    currentPage = 0;

                    recordsStatus =
                        listPlayers(displayedPlayers);
                }

                if (recordsStatus != StatisticsStatus::Success) {
                    drawStatisticsError(recordsStatus);
                }

                else if (displayedPlayers.empty()) {
                    DrawText(
                        "Nenhum jogador cadastrado.",
                        40, 190, 20,
                        secondaryTextColor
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

                        drawStatisticsRecord(
                            renderer,
                            displayedPlayers[i],
                            y,
                            textColor,
                            secondaryTextColor
                        );

                        y += 80;
                    }

                    renderer.drawPageNavigation(
                        currentPage,
                        displayedPlayers.size(),
                        STATISTICS_PAGE_SIZE,
                        secondaryTextColor
                    );
                }

                if (!matchMessage.empty()) {
                    renderer.drawFittedText(
                        matchMessage.c_str(),
                        40, 570, 18, 720,
                        showBlurredBackground ? WHITE : DARKGREEN
                    );

                    if (renderer.BotaoClicado(btnViewRanking, "RANKING", 18)) {
                        currentPage = 0;

                        recordsStatus =
                            getRanking(displayedPlayers);

                        telaAtual = TELA_RANKING;
                    }
                }

                if (renderer.BotaoClicado(btnVoltar, "VOLTAR", 20)) {
                    telaAtual = TELA_MENU;
                }
            } break;

            case TELA_RANKING: {
                DrawText(
                    "RANKING",
                    320, 90, 32,
                    BUTTON_COLOR
                );

                if (recordsStatus != StatisticsStatus::Success) {
                    drawStatisticsError(recordsStatus);
                }

                else if (displayedPlayers.empty()) {
                    DrawText(
                        "Nenhum jogador cadastrado.",
                        40, 190, 20,
                        secondaryTextColor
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

                        const Statistics& player =
                            displayedPlayers[i];

                        DrawText(
                            TextFormat(
                                "%d.",
                                static_cast<int>(i + 1)
                            ),
                            40, y, 22, textColor
                        );

                        renderer.drawFittedText(
                            player.name,
                            100, y, 22, 460, textColor
                        );

                        DrawText(
                            TextFormat(
                                "%d pts",
                                player.highestScore
                            ),
                            590, y, 20, textColor
                        );

                        y += 45;
                    }

                    renderer.drawPageNavigation(
                        currentPage,
                        displayedPlayers.size(),
                        RANKING_PAGE_SIZE,
                        secondaryTextColor
                    );
                }

                if (renderer.BotaoClicado(btnVoltar, "VOLTAR", 20)) {
                    telaAtual = TELA_MENU;
                }
            } break;

            case TELA_CREDITOS: {
                renderer.drawCenteredText(
                    "CRÉDITOS",
                    75, 36, BUTTON_COLOR
                );

                // Programming team
                renderer.drawCenteredText(
                    "PROGRAMAÇÃO",
                    150, 24, BUTTON_COLOR
                );

                renderer.drawCenteredText(
                    "Sofia Macêdo",
                    185, 20, textColor
                );

                renderer.drawCenteredText(
                    "Dimitri Franco",
                    215, 20, textColor
                );

                renderer.drawCenteredText(
                    "Guilherme Ramiro",
                    245, 20, textColor
                );

                // Art team
                renderer.drawCenteredText(
                    "ARTE",
                    290, 24, BUTTON_COLOR
                );

                renderer.drawCenteredText(
                    "Felipe Tinel",
                    325, 20, textColor
                );

                renderer.drawCenteredText(
                    "Luiza Abbehusen",
                    355, 20, textColor
                );

                // Special thanks
                renderer.drawCenteredText(
                    "AGRADECIMENTO ESPECIAL",
                    400, 24, BUTTON_COLOR
                );

                renderer.drawCenteredText(
                    "Professora Maria Inês V. Restovic",
                    435, 20, textColor
                );

                if (renderer.BotaoClicado(btnVoltar, "VOLTAR", 20)) {
                    telaAtual = TELA_MENU;
                }
            } break;

            case TELA_JOGO:
                break; // tratado no início do loop
        }

        renderer.endFrame();
    }
}

void carregarMenu() {
    InitWindow(
        MENU_WIDTH,
        MENU_HEIGHT,
        "MAEL - O Despertar"
    );

    SetExitKey(KEY_NULL);   // ESC não fecha a janela; o jogo usa ESC para voltar ao menu
    SetTargetFPS(60);

    GameAssets assets{};

    if (!loadGameAssets(assets)) {
        std::cerr << "Erro ao carregar as texturas!"
                  << std::endl;

        CloseWindow();
        return;
    }

    std::cout << "Floor: "
              << assets.tower.width
              << "x"
              << assets.floor.height
              << std::endl; //DEBUG

    runMenu(assets);

    unloadGameAssets(assets);
    CloseWindow();
}
