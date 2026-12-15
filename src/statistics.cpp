#include "statistics.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace {

constexpr char STATISTICS_FILE[] = "data/estatisticas.dat";
constexpr std::size_t MAX_NAME_LENGTH = sizeof(Statistics::name) - 1;

std::string trimName(const std::string& name) {
    const std::size_t first = name.find_first_not_of(" \t\r\n\f\v");

    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = name.find_last_not_of(" \t\r\n\f\v");

    return name.substr(first, last - first + 1);
}

std::string normalizeName(const std::string& name) {
    std::string normalized = trimName(name);

    for (char& character : normalized) {
        if (character >= 'A' && character <= 'Z') {
            character = character - 'A' + 'a';
        }
    }

    return normalized;
}

bool isValidName(const std::string& name) {
    return !name.empty() &&
           name.size() <= MAX_NAME_LENGTH &&
           name.find('\0') == std::string::npos;
}

std::size_t findPlayerIndex(const std::vector<Statistics>& players,
                            const std::string& name) {
    const std::string normalizedName = normalizeName(name);

    for (std::size_t i = 0; i < players.size(); i++) {
        if (normalizeName(players[i].name) == normalizedName) {
            return i;
        }
    }

    return players.size();
}

}

StatisticsStatus listPlayers(std::vector<Statistics>& players) {
    players.clear();

    std::ifstream file(STATISTICS_FILE, std::ios::binary);

    if (!file.is_open()) {
        std::error_code error;

        const bool exists =
            std::filesystem::exists(STATISTICS_FILE, error);

        if (!exists && !error) {
            return StatisticsStatus::Success;
        }

        return StatisticsStatus::FileError;
    }

    Statistics player{};

    while (file.read(reinterpret_cast<char*>(&player),
                     sizeof(Statistics))) {

        if (std::memchr(player.name, '\0', sizeof(player.name)) == nullptr) {
            players.clear();
            return StatisticsStatus::FileError;
        }

        players.push_back(player);
    }

    if (file.bad() || !file.eof() || file.gcount() != 0) {
        players.clear();
        return StatisticsStatus::FileError;
    }

    return StatisticsStatus::Success;
}

StatisticsStatus findPlayer(const std::string& name,
                            Statistics& player) {
    const std::string cleanName = trimName(name);

    if (!isValidName(cleanName)) {
        return StatisticsStatus::InvalidName;
    }

    std::vector<Statistics> players;

    const StatisticsStatus status = listPlayers(players);

    if (status != StatisticsStatus::Success) {
        return status;
    }

    const std::size_t index = findPlayerIndex(players, cleanName);

    if (index == players.size()) {
        return StatisticsStatus::NotFound;
    }

    player = players[index];

    return StatisticsStatus::Success;
}

StatisticsStatus registerPlayer(const std::string& name) {
    const std::string cleanName = trimName(name);

    if (!isValidName(cleanName)) {
        return StatisticsStatus::InvalidName;
    }

    Statistics existingPlayer{};

    const StatisticsStatus status =
        findPlayer(cleanName, existingPlayer);

    if (status == StatisticsStatus::Success) {
        return StatisticsStatus::AlreadyExists;
    }

    if (status != StatisticsStatus::NotFound) {
        return status;
    }

    Statistics player{};

    std::copy(cleanName.begin(), cleanName.end(), player.name);

    std::ofstream file(
        STATISTICS_FILE,
        std::ios::binary | std::ios::app
    );

    if (!file.is_open()) {
        return StatisticsStatus::FileError;
    }

    file.write(
        reinterpret_cast<const char*>(&player),
        sizeof(Statistics)
    );

    file.close();

    return file ? StatisticsStatus::Success
                : StatisticsStatus::FileError;
}

StatisticsStatus updateStatistics(const std::string& name,
                                  bool won,
                                  int score,
                                  int completedLevels) {
    const std::string cleanName = trimName(name);

    if (!isValidName(cleanName)) {
        return StatisticsStatus::InvalidName;
    }

    std::vector<Statistics> players;

    const StatisticsStatus status = listPlayers(players);

    if (status != StatisticsStatus::Success) {
        return status;
    }

    const std::size_t index = findPlayerIndex(players, cleanName);

    if (index == players.size()) {
        return StatisticsStatus::NotFound;
    }

    Statistics& player = players[index];

    player.gamesPlayed++;

    if (won) {
        player.wins++;
    } else {
        player.losses++;
    }

    if (score > player.highestScore) {
        player.highestScore = score;
    }

    player.completedLevels += completedLevels;

    std::fstream file(
        STATISTICS_FILE,
        std::ios::binary | std::ios::in | std::ios::out
    );

    if (!file.is_open()) {
        return StatisticsStatus::FileError;
    }

    const std::streamoff offset =
        static_cast<std::streamoff>(index * sizeof(Statistics));

    file.seekp(offset, std::ios::beg);

    file.write(
        reinterpret_cast<const char*>(&player),
        sizeof(Statistics)
    );

    file.close();

    return file ? StatisticsStatus::Success
                : StatisticsStatus::FileError;
}

StatisticsStatus getRanking(std::vector<Statistics>& players) {
    const StatisticsStatus status = listPlayers(players);

    if (status != StatisticsStatus::Success) {
        return status;
    }

    std::stable_sort(
        players.begin(),
        players.end(),
        [](const Statistics& first, const Statistics& second) {
            return first.highestScore > second.highestScore;
        }
    );

    return StatisticsStatus::Success;
}
