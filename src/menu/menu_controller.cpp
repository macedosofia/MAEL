#include "menu/menu_controller.h"
#include "menu/menu_theme.h"

#include <fstream>
#include <iostream>

using namespace MenuTheme;

void MenuController::run() {
    InitWindow(
        MENU_WIDTH,
        MENU_HEIGHT,
        "MAEL - O Despertar"
    );

    SetExitKey(KEY_NULL);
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

void MenuController::runMenu(
    const GameAssets& assets
) {
    MenuRenderer renderer;

    if (!renderer.initialize()) {
        return;
    }

    SetWindowState(FLAG_BORDERLESS_WINDOWED_MODE);

    rulesLoaded_ = loadRules();

    while (!WindowShouldClose() && !sair) {
        if (telaAtual == TELA_JOGO) {
            startGame(assets);
            continue;
        }

        const bool secondaryScreen =
            isSecondaryScreen();

        const bool showBlurredBackground =
            secondaryScreen &&
            renderer.hasSecondaryBackground();

        const Color textColor =
            showBlurredBackground ? WHITE : BLACK;

        const Color secondaryTextColor =
            showBlurredBackground ? WHITE : DARKGRAY;

        renderer.beginFrame(secondaryScreen);

        drawCurrentScreen(
            renderer,
            textColor,
            secondaryTextColor,
            showBlurredBackground
        );

        renderer.endFrame();
    }
}

bool MenuController::loadRules() {
    rulesLines_.clear();

    std::ifstream file("data/regras.txt");

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        rulesLines_.push_back(line);
    }

    return file.eof() && !file.bad();
}

bool MenuController::isSecondaryScreen() const {
    return telaAtual == TELA_REGRAS ||
           telaAtual == TELA_STATISTICS ||
           telaAtual == TELA_RANKING ||
           telaAtual == TELA_CREDITOS ||
           telaAtual == TELA_IDENTIFICATION;
}

void MenuController::startGame(
    const GameAssets& assets
) {
    ClearWindowState(FLAG_BORDERLESS_WINDOWED_MODE);

    const GameResult result = runGame(assets);

    if (!WindowShouldClose()) {
        SetWindowSize(MENU_WIDTH, MENU_HEIGHT);
        SetWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
    }

    processGameResult(result);
}

void MenuController::processGameResult(
    const GameResult& result
) {
    if (result.outcome == GameOutcome::Error) {
        menuError_ = result.errorMessage
            ? result.errorMessage
            : "Erro ao executar a partida.";

        telaAtual = TELA_MENU;
        return;
    }

    const bool won =
        result.outcome == GameOutcome::Victory;

    const StatisticsStatus updateStatus =
        updateStatistics(
            playerName_,
            won,
            result.score,
            result.completedLevels
        );

    if (updateStatus != StatisticsStatus::Success) {
        menuError_ =
            "Erro ao registrar o resultado da partida.";

        std::cerr << menuError_ << std::endl;

        telaAtual = TELA_MENU;
        return;
    }

    if (WindowShouldClose()) {
        sair = true;
        return;
    }

    const char* outcomeText =
        "Interrompida (derrota)";

    if (result.outcome == GameOutcome::Victory) {
        outcomeText = "Vitoria";
    }
    else if (result.outcome == GameOutcome::Defeat) {
        outcomeText = "Derrota";
    }

    matchMessage_ = TextFormat(
        "Última partida: %s | Pontos: %d | Fases: %d",
        outcomeText,
        result.score,
        result.completedLevels
    );

    searchName_ = playerName_;

    searchPlayer(playerName_);

    telaAtual = TELA_STATISTICS;
}

void MenuController::drawCurrentScreen(
    const MenuRenderer& renderer,
    Color textColor,
    Color secondaryTextColor,
    bool showBlurredBackground
) {
    switch (telaAtual) {
        case TELA_MENU: {
            const auto action =
                MenuScreens::drawMainScreen(renderer);

            handleMainAction(action);

            MenuScreens::drawMainError(
                renderer,
                menuError_
            );

            break;
        }

        case TELA_IDENTIFICATION: {
            const auto action =
                MenuScreens::drawIdentificationScreen(
                    renderer,
                    playerName_,
                    textColor,
                    secondaryTextColor
                );

            handleIdentificationAction(action);

            MenuScreens::drawIdentificationError(
                identificationError_
            );

            break;
        }

        case TELA_REGRAS: {
            if (MenuScreens::drawRulesScreen(
                    renderer,
                    rulesLines_,
                    rulesLoaded_,
                    currentPage_,
                    textColor,
                    secondaryTextColor
                )) {

                telaAtual = TELA_MENU;
            }

            break;
        }

        case TELA_STATISTICS: {
            const auto action =
                MenuScreens::drawStatisticsSearch(
                    renderer,
                    searchName_,
                    textColor
                );

            handleStatisticsAction(action);

            const auto navigation =
                MenuScreens::drawStatisticsResults(
                    renderer,
                    displayedPlayers_,
                    recordsStatus_,
                    currentPage_,
                    matchMessage_,
                    textColor,
                    secondaryTextColor,
                    showBlurredBackground ? WHITE : DARKGREEN
                );

            handleStatisticsNavigation(navigation);

            break;
        }

        case TELA_RANKING: {
            if (MenuScreens::drawRankingScreen(
                    renderer,
                    displayedPlayers_,
                    recordsStatus_,
                    currentPage_,
                    textColor,
                    secondaryTextColor
                )) {

                telaAtual = TELA_MENU;
            }

            break;
        }

        case TELA_CREDITOS: {
            if (MenuScreens::drawCreditsScreen(
                    renderer,
                    textColor
                )) {

                telaAtual = TELA_MENU;
            }

            break;
        }

        case TELA_JOGO:
            break;
    }
}

void MenuController::handleMainAction(
    MenuScreens::MainAction action
) {
    using MenuScreens::MainAction;

    switch (action) {
        case MainAction::Play:
            playerName_.clear();
            identificationError_.clear();
            menuError_.clear();
            matchMessage_.clear();

            telaAtual = TELA_IDENTIFICATION;
            break;

        case MainAction::Rules:
            currentPage_ = 0;
            telaAtual = TELA_REGRAS;
            break;

        case MainAction::Statistics:
            searchName_.clear();
            matchMessage_.clear();

            currentPage_ = 0;

            recordsStatus_ =
                listPlayers(displayedPlayers_);

            telaAtual = TELA_STATISTICS;
            break;

        case MainAction::Ranking:
            openRanking();
            break;

        case MainAction::Credits:
            telaAtual = TELA_CREDITOS;
            break;

        case MainAction::Exit:
            sair = true;
            break;

        case MainAction::None:
            break;
    }
}

void MenuController::handleIdentificationAction(
    MenuScreens::IdentificationAction action
) {
    using MenuScreens::IdentificationAction;

    switch (action) {
        case IdentificationAction::Back:
            telaAtual = TELA_MENU;
            break;

        case IdentificationAction::Continue:
            identifyPlayer();
            break;

        case IdentificationAction::None:
            break;
    }
}

void MenuController::identifyPlayer() {
    Statistics player{};

    StatisticsStatus status =
        findPlayer(playerName_, player);

    if (status == StatisticsStatus::Success) {
        playerName_ = player.name;
    }
    else if (status == StatisticsStatus::NotFound) {
        status = registerPlayer(playerName_);
    }

    if (status == StatisticsStatus::Success ||
        status == StatisticsStatus::AlreadyExists) {

        identificationError_.clear();
        telaAtual = TELA_JOGO;
    }
    else if (status == StatisticsStatus::InvalidName) {
        identificationError_ =
            "Informe um nome válido.";
    }
    else {
        identificationError_ =
            "Erro ao acessar o arquivo de estatísticas.";
    }
}

void MenuController::handleStatisticsAction(
    MenuScreens::StatisticsAction action
) {
    using MenuScreens::StatisticsAction;

    switch (action) {
        case StatisticsAction::Search:
            searchPlayer(searchName_);
            break;

        case StatisticsAction::List:
            searchName_.clear();
            currentPage_ = 0;

            recordsStatus_ =
                listPlayers(displayedPlayers_);

            break;

        case StatisticsAction::None:
            break;
    }
}

void MenuController::handleStatisticsNavigation(
    MenuScreens::StatisticsNavigation navigation
) {
    using MenuScreens::StatisticsNavigation;

    switch (navigation) {
        case StatisticsNavigation::Ranking:
            openRanking();
            break;

        case StatisticsNavigation::Back:
            telaAtual = TELA_MENU;
            break;

        case StatisticsNavigation::None:
            break;
    }
}

void MenuController::searchPlayer(
    const std::string& name
) {
    currentPage_ = 0;
    displayedPlayers_.clear();

    Statistics player{};

    recordsStatus_ =
        findPlayer(name, player);

    if (recordsStatus_ == StatisticsStatus::Success) {
        displayedPlayers_.push_back(player);
    }
}

void MenuController::openRanking() {
    currentPage_ = 0;

    recordsStatus_ =
        getRanking(displayedPlayers_);

    telaAtual = TELA_RANKING;
}
