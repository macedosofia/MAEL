#ifndef STATISTICS_H
#define STATISTICS_H

#include <string>
#include <vector>

struct Statistics {
    char name[40];
    int gamesPlayed;
    int wins;
    int losses;
    int highestScore;
    int completedLevels;
};

enum class StatisticsStatus {
    Success,
    NotFound,
    AlreadyExists,
    InvalidName,
    FileError
};

StatisticsStatus registerPlayer(const std::string& name);

StatisticsStatus findPlayer(const std::string& name, Statistics& player);

StatisticsStatus updateStatistics(const std::string& name,
                                  bool won,
                                  int score,
                                  int completedLevels);

StatisticsStatus listPlayers(std::vector<Statistics>& players);

StatisticsStatus getRanking(std::vector<Statistics>& players);

#endif
