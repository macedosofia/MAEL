#ifndef MENU_SCREENS_H
#define MENU_SCREENS_H

#include "menu/menu_renderer.h"
#include "statistics.h"

#include <cstddef>
#include <string>
#include <vector>

namespace MenuScreens {

enum class MainAction {
    None,
    Play,
    Rules,
    Statistics,
    Ranking,
    Credits,
    Exit
};

enum class IdentificationAction {
    None,
    Continue,
    Back
};

enum class StatisticsAction {
    None,
    Search,
    List
};

enum class StatisticsNavigation {
    None,
    Ranking,
    Back
};

MainAction drawMainScreen(
    const MenuRenderer& renderer
);

void drawMainError(
    const MenuRenderer& renderer,
    const std::string& error
);

IdentificationAction drawIdentificationScreen(
    const MenuRenderer& renderer,
    std::string& playerName,
    Color textColor,
    Color secondaryTextColor
);

void drawIdentificationError(
    const std::string& error
);

bool drawRulesScreen(
    const MenuRenderer& renderer,
    const std::vector<std::string>& rulesLines,
    bool rulesLoaded,
    std::size_t& currentPage,
    Color textColor,
    Color secondaryTextColor
);

StatisticsAction drawStatisticsSearch(
    const MenuRenderer& renderer,
    std::string& searchName,
    Color textColor
);

StatisticsNavigation drawStatisticsResults(
    const MenuRenderer& renderer,
    const std::vector<Statistics>& displayedPlayers,
    StatisticsStatus recordsStatus,
    std::size_t& currentPage,
    const std::string& matchMessage,
    Color textColor,
    Color secondaryTextColor,
    Color matchColor
);

bool drawRankingScreen(
    const MenuRenderer& renderer,
    const std::vector<Statistics>& displayedPlayers,
    StatisticsStatus recordsStatus,
    std::size_t& currentPage,
    Color textColor,
    Color secondaryTextColor
);

bool drawCreditsScreen(
    const MenuRenderer& renderer,
    Color textColor
);

}

#endif
