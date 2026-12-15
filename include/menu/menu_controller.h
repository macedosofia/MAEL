#ifndef MENU_CONTROLLER_H
#define MENU_CONTROLLER_H

#include "game.h"
#include "statistics.h"
#include "menu/menu_renderer.h"
#include "menu/menu_screens.h"

#include <cstddef>
#include <string>
#include <vector>

class MenuController {
public:
    void run();

private:
    enum EstadoTela {
        TELA_MENU,
        TELA_JOGO,
        TELA_REGRAS,
        TELA_RANKING,
        TELA_CREDITOS,
        TELA_IDENTIFICATION,
        TELA_STATISTICS
    };

    EstadoTela telaAtual = TELA_MENU;
    bool sair = false;

    std::string playerName_;
    std::string identificationError_;
    std::string menuError_;
    std::string matchMessage_;

    std::string searchName_;

    std::vector<Statistics> displayedPlayers_;

    StatisticsStatus recordsStatus_ =
        StatisticsStatus::Success;

    std::size_t currentPage_ = 0;

    std::vector<std::string> rulesLines_;
    bool rulesLoaded_ = false;

    void runMenu(const GameAssets& assets);

    bool loadRules();

    void startGame(const GameAssets& assets);

    void processGameResult(
        const GameResult& result
    );

    void drawCurrentScreen(
        const MenuRenderer& renderer,
        Color textColor,
        Color secondaryTextColor,
        bool showBlurredBackground
    );

    void handleMainAction(
        MenuScreens::MainAction action
    );

    void handleIdentificationAction(
        MenuScreens::IdentificationAction action
    );

    void identifyPlayer();

    void handleStatisticsAction(
        MenuScreens::StatisticsAction action
    );

    void handleStatisticsNavigation(
        MenuScreens::StatisticsNavigation navigation
    );

    void searchPlayer(const std::string& name);

    void openRanking();

    bool isSecondaryScreen() const;
};

#endif
