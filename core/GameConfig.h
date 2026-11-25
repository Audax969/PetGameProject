#pragma once

#include <array>
#include <utility>

namespace GameConfig {
inline constexpr int Columns = 5;
inline constexpr int Rows = 5;
inline constexpr int ParrotSpawnChanceWithoutLevelFive = 10;
inline constexpr int ParrotSpawnChanceWithLevelFive = 25;
inline constexpr int LevelFiveMergeBonus = 100;
inline constexpr int CatMergeScoreMultiplier = 10;
inline constexpr int LevelFiveFeedingScore = 60;
inline constexpr int ParrotPairScore = 25;
inline constexpr int GravityIntervalMs = 550;
inline constexpr std::array<std::pair<int, int>, 4> NeighborOffsets{{
    {1, 0}, {-1, 0}, {0, 1}, {0, -1}
}};
}
