#include "menu/menu_screens.h"
#include "menu/menu_theme.h"

#include <initializer_list>

using namespace MenuTheme;

namespace {

constexpr std::size_t STATISTICS_PAGE_SIZE = 4;
constexpr std::size_t RANKING_PAGE_SIZE = 7;
constexpr std::size_t RULES_PAGE_SIZE = 13;

constexpr Rectangle btnVoltar = {40, 510, 160, 45};

bool drawBackButton(const MenuRenderer& renderer) {
    return renderer.BotaoClicado(
        btnVoltar, "VOLTAR", 20
    );
}

void updateNameInput(std::string& name) {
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

void drawStatisticsRecord(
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

void drawStatisticsError(StatisticsStatus status) {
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

bool hasAvailableRecords(
    StatisticsStatus status,
    const std::vector<Statistics>& players,
    Color textColor
) {
    if (status != StatisticsStatus::Success) {
        drawStatisticsError(status);
        return false;
    }

    if (players.empty()) {
        DrawText(
            "Nenhum jogador cadastrado.",
            40, 190, 20, textColor
        );

        return false;
    }

    return true;
}

void drawCreditGroup(
    const MenuRenderer& renderer,
    const char* title,
    int y,
    std::initializer_list<const char*> names,
    Color textColor
) {
    constexpr int TITLE_FONT_SIZE = 24;
    constexpr int NAME_FONT_SIZE = 20;
    constexpr int TITLE_SPACING = 35;
    constexpr int NAME_SPACING = 30;

    renderer.drawCenteredText(
        title, y, TITLE_FONT_SIZE, BUTTON_COLOR
    );

    y += TITLE_SPACING;

    for (const char* name : names) {
        renderer.drawCenteredText(
            name, y, NAME_FONT_SIZE, textColor
        );

        y += NAME_SPACING;
    }
}

}

namespace MenuScreens {

MainAction drawMainScreen(
    const MenuRenderer& renderer
) {
    constexpr Rectangle btnJogar      = {250, 180, 300, 55};
    constexpr Rectangle btnRegras     = {250, 240, 300, 55};
    constexpr Rectangle btnStatistics = {250, 300, 300, 55};
    constexpr Rectangle btnRanking    = {250, 360, 300, 55};
    constexpr Rectangle btnCreditos   = {250, 420, 300, 55};
    constexpr Rectangle btnSair       = {250, 480, 300, 55};

    MainAction action = MainAction::None;

    if (renderer.BotaoClicado(btnJogar, "JOGAR", 24)) {
        action = MainAction::Play;
    }

    if (renderer.BotaoClicado(btnRegras, "REGRAS", 24)) {
        action = MainAction::Rules;
    }

    if (renderer.BotaoClicado(btnStatistics, "ESTATÍSTICAS", 24)) {
        action = MainAction::Statistics;
    }

    if (renderer.BotaoClicado(btnRanking, "RANKING", 24)) {
        action = MainAction::Ranking;
    }

    if (renderer.BotaoClicado(btnCreditos, "CRÉDITOS", 24)) {
        action = MainAction::Credits;
    }

    if (renderer.BotaoClicado(btnSair, "SAIR", 24)) {
        action = MainAction::Exit;
    }

    return action;
}

void drawMainError(
    const MenuRenderer& renderer,
    const std::string& error
) {
    if (!error.empty()) {
        renderer.drawFittedText(
            error.c_str(),
            40, 555, 20, 720, RED
        );
    }
}

IdentificationAction drawIdentificationScreen(
    const MenuRenderer& renderer,
    std::string& playerName,
    Color textColor,
    Color secondaryTextColor
) {
    constexpr Rectangle nameBox = {80, 210, 640, 50};
    constexpr Rectangle btnContinue = {250, 320, 300, 55};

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
            btnContinue, "CONTINUAR", 24
        );

    const bool backClicked =
        drawBackButton(renderer);

    if (backClicked || IsKeyPressed(KEY_ESCAPE)) {
        return IdentificationAction::Back;
    }

    if (continueClicked || IsKeyPressed(KEY_ENTER)) {
        return IdentificationAction::Continue;
    }

    return IdentificationAction::None;
}

void drawIdentificationError(
    const std::string& error
) {
    if (!error.empty()) {
        DrawText(
            error.c_str(),
            80, 410, 20, RED
        );
    }
}

bool drawRulesScreen(
    const MenuRenderer& renderer,
    const std::vector<std::string>& rulesLines,
    bool rulesLoaded,
    std::size_t& currentPage,
    Color textColor,
    Color secondaryTextColor
) {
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

    return drawBackButton(renderer);
}

StatisticsAction drawStatisticsSearch(
    const MenuRenderer& renderer,
    std::string& searchName,
    Color textColor
) {
    constexpr Rectangle searchBox = {40, 130, 420, 40};
    constexpr Rectangle btnSearch = {480, 130, 130, 40};
    constexpr Rectangle btnList   = {630, 130, 130, 40};

    DrawText(
        "ESTATÍSTICAS",
        280, 55, 32, BUTTON_COLOR
    );

    DrawText(
        "Buscar jogador pelo nome:",
        40, 100, 20, textColor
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
            btnSearch, "BUSCAR", 20
        );

    const bool listClicked =
        renderer.BotaoClicado(
            btnList, "LISTAR", 20
        );

    if (searchClicked || IsKeyPressed(KEY_ENTER)) {
        return StatisticsAction::Search;
    }

    if (listClicked) {
        return StatisticsAction::List;
    }

    return StatisticsAction::None;
}

StatisticsNavigation drawStatisticsResults(
    const MenuRenderer& renderer,
    const std::vector<Statistics>& displayedPlayers,
    StatisticsStatus recordsStatus,
    std::size_t& currentPage,
    const std::string& matchMessage,
    Color textColor,
    Color secondaryTextColor,
    Color matchColor
) {
    constexpr Rectangle btnViewRanking = {630, 55, 130, 40};

    if (hasAvailableRecords(
            recordsStatus,
            displayedPlayers,
            secondaryTextColor
        )) {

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

    StatisticsNavigation navigation =
        StatisticsNavigation::None;

    if (!matchMessage.empty()) {
        renderer.drawFittedText(
            matchMessage.c_str(),
            40, 570, 18, 720, matchColor
        );

        if (renderer.BotaoClicado(
                btnViewRanking, "RANKING", 18
            )) {

            navigation = StatisticsNavigation::Ranking;
        }
    }

    if (drawBackButton(renderer)) {
        navigation = StatisticsNavigation::Back;
    }

    return navigation;
}

bool drawRankingScreen(
    const MenuRenderer& renderer,
    const std::vector<Statistics>& displayedPlayers,
    StatisticsStatus recordsStatus,
    std::size_t& currentPage,
    Color textColor,
    Color secondaryTextColor
) {
    DrawText(
        "RANKING",
        320, 90, 32, BUTTON_COLOR
    );

    if (hasAvailableRecords(
            recordsStatus,
            displayedPlayers,
            secondaryTextColor
        )) {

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

    return drawBackButton(renderer);
}

bool drawCreditsScreen(
    const MenuRenderer& renderer,
    Color textColor
) {
    renderer.drawCenteredText(
        "CRÉDITOS",
        75, 36, BUTTON_COLOR
    );

    drawCreditGroup(
        renderer,
        "PROGRAMAÇÃO",
        150,
        {
            "Sofia Macêdo",
            "Dimitri Franco",
            "Guilherme Ramiro"
        },
        textColor
    );

    drawCreditGroup(
        renderer,
        "ARTE",
        290,
        {
            "Felipe Tinel",
            "Luiza Abbehusen"
        },
        textColor
    );

    drawCreditGroup(
        renderer,
        "AGRADECIMENTO ESPECIAL",
        400,
        {
            "Professora Maria Inês V. Restovic"
        },
        textColor
    );

    return drawBackButton(renderer);
}

}
