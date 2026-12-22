#include "GameModel.h"
#include <QRandomGenerator>
#include <QtMath>

#include "core/ControlStrategy.h"

GameModel::GameModel() { reset(); }

void GameModel::setGravity(int direction, int start) {
    ktick = direction;
    begin = start;
    stabilizeBoard();
}
void GameModel::reset() {
    for (auto &row : board_)
        for (auto &cell : row)
            cell.reset();
    score_ = 0;
    over_ = false;
    spawn();
}

void GameModel::move(int dx) {
    if (over_ || (dx != -1 && dx != 1)) return;
    const int next = x_ + dx;
    if (next < 0 || next >= GameConfig::Columns) return;
    if (occupied(next, y_)) {
        if (mergeWith(next, y_)) {
            stabilizeBoard();
            spawn();
        }
        return;
    }
    x_ = next;
}

void GameModel::tick() {

    if (over_) return;
    if (y_ + ktick < GameConfig::Rows && y_ +ktick >= 0 && !occupied(x_, y_ + ktick)) {
        y_+= ktick;
        return;
    }
    settle();
    spawn();
}

void GameModel::hardDrop() {
    if (over_) return;
    while (y_ + ktick < GameConfig::Rows && y_ +ktick >= 0 && !occupied(x_, y_ + ktick)) y_+= ktick;
    settle();
    spawn();
}

const GameModel::Board &GameModel::board() const { return board_; }
int GameModel::activeX() const { return x_; }
int GameModel::activeY() const { return y_; }
const Pet &GameModel::activePet() const { return active_; }
int GameModel::score() const { return score_; }
bool GameModel::isOver() const { return over_; }

bool GameModel::occupied(int x, int y) const {
    return y >= 0 && y < GameConfig::Rows && board_[y][x].has_value();
}

bool GameModel::hasLevelFiveCat() const {
    for (const auto &row : board_)
        for (const auto &cell : row)
            if (cell && cell->type == PetType::Cat && cell->level == 5) return true;
    return false;
}

void GameModel::spawn() {
    y_ = begin;
    std::array<int, GameConfig::Columns> availableColumns{};
    int availableCount = 0;
    for (int column = 0; column < GameConfig::Columns; ++column) {
        if (!occupied(column, y_)) availableColumns[availableCount++] = column;
    }
    if (availableCount == 0) {
        x_ = GameConfig::Columns / 2;
        over_ = true;
        return;
    }
    x_ = availableColumns[QRandomGenerator::global()->bounded(availableCount)];

    const int parrotChance = hasLevelFiveCat()
        ? GameConfig::ParrotSpawnChanceWithLevelFive
        : GameConfig::ParrotSpawnChanceWithoutLevelFive;
    active_ = QRandomGenerator::global()->bounded(100) < parrotChance
        ? Pet{PetType::Parrot, 1} : Pet{PetType::Cat, 1};
}

void GameModel::settle() {
    board_[y_][x_] = active_;
    stabilizeBoard();
}

bool GameModel::mergeWith(int x, int y) {
    Pet &target = *board_[y][x];
    if (active_.type == PetType::Cat && target.type == PetType::Cat && active_.level == target.level) {
        if (active_.level == 5) {
            board_[y][x].reset();
            score_ += GameConfig::LevelFiveMergeBonus;
        } else {
            ++target.level;
            score_ += target.level * GameConfig::CatMergeScoreMultiplier;
        }
        return true;
    }
    const bool catAndParrot =
        (active_.type == PetType::Cat && active_.level == 5 && target.type == PetType::Parrot) ||
        (active_.type == PetType::Parrot && target.type == PetType::Cat && target.level == 5);
    if (catAndParrot) {
        board_[y][x].reset();
        score_ += GameConfig::LevelFiveFeedingScore;
        return true;
    }
    if (active_.type == PetType::Parrot && target.type == PetType::Parrot) {
        board_[y][x].reset();
        mergeClosestCats();
        score_ += GameConfig::ParrotPairScore;
        return true;
    }
    return false;
}

bool GameModel::inside(int x, int y) const {
    return x >= 0 && x < GameConfig::Columns && y >= 0 && y < GameConfig::Rows;
}

bool GameModel::resolveAt(int x, int y) {
    if (!board_[y][x]) return false;
    Pet &pet = *board_[y][x];
    if (pet.type == PetType::Cat) {
        for (const auto &[dx, dy] : GameConfig::NeighborOffsets) {
            const int nx = x + dx, ny = y + dy;
            if (!inside(nx, ny) || !board_[ny][nx]) continue;
            const Pet neighbor = *board_[ny][nx];
            if (neighbor.type == PetType::Cat && neighbor.level == pet.level) {
                if (pet.level == 5) {
                    board_[ny][nx].reset();
                    board_[y][x].reset();
                    score_ += GameConfig::LevelFiveMergeBonus;
                } else {
                    board_[ny][nx].reset();
                    ++pet.level;
                    score_ += pet.level * GameConfig::CatMergeScoreMultiplier;
                }
                return true;
            }
            if (pet.level == 5 && neighbor.type == PetType::Parrot) {
                board_[ny][nx].reset();
                board_[y][x].reset();
                score_ += GameConfig::LevelFiveFeedingScore;
                return true;
            }
        }
    } else {
        for (const auto &[dx, dy] : GameConfig::NeighborOffsets) {
            const int nx = x + dx, ny = y + dy;
            if (inside(nx, ny) && board_[ny][nx] && board_[ny][nx]->type == PetType::Parrot) {
                board_[ny][nx].reset();
                board_[y][x].reset();
                mergeClosestCats();
                score_ += GameConfig::ParrotPairScore;
                return true;
            }
        }
    }
    return false;
}

void GameModel::applyGravity() {
    for (int x = 0; x < GameConfig::Columns; ++x) {

        if (ktick == 1){
            int destination = GameConfig::Rows - 1;
            for (int y = GameConfig::Rows - 1; y >= 0; --y) {
                if (!board_[y][x]) continue;
                if (destination != y) {
                    board_[destination][x] = board_[y][x];
                    board_[y][x].reset();
                }
                --destination;
            }
        }
        else {int destination = 0;
            for (int y = 0; y<=GameConfig::Rows-1; ++y) {

            if (!board_[y][x]) continue;
            if (destination != y) {
                board_[destination][x] = board_[y][x];
                board_[y][x].reset();
            }
            ++destination;
        }


        }
    }
}

void GameModel::stabilizeBoard() {
    while (true) {
        applyGravity();
        bool merged = false;
        if (ktick == 1) {
            for (int y = GameConfig::Rows - 1; y >= 0; --y)
                for (int x = 0; x < GameConfig::Columns; ++x)
                    if (resolveAt(x, y)) merged = true;
            if (!merged) break;
        }
        else {
            for (int y = 0; y <= GameConfig::Rows - 1; ++y)
                for (int x = 0; x < GameConfig::Columns; ++x)
                    if (resolveAt(x, y)) merged = true;
            if (!merged) break;
        }
        }
    }


void GameModel::mergeClosestCats() {
    int bestDistance = 1000, ax = -1, ay = -1, bx = -1, by = -1;
    for (int y1 = 0; y1 < GameConfig::Rows; ++y1) for (int x1 = 0; x1 < GameConfig::Columns; ++x1) {
        if (!board_[y1][x1] || board_[y1][x1]->type != PetType::Cat) continue;
        for (int y2 = y1; y2 < GameConfig::Rows; ++y2) for (int x2 = 0; x2 < GameConfig::Columns; ++x2) {
            if (y1 == y2 && x2 <= x1) continue;
            if (!board_[y2][x2] || board_[y2][x2]->type != PetType::Cat ||
                board_[y1][x1]->level != board_[y2][x2]->level) continue;
            const int distance = qAbs(x1 - x2) + qAbs(y1 - y2);
            if (distance < bestDistance) {
                bestDistance = distance; ax = x1; ay = y1; bx = x2; by = y2;
            }
        }
    }
    if (ax < 0) return;
    const int level = board_[ay][ax]->level;
    if (level == 5) {
        board_[ay][ax].reset();
        board_[by][bx].reset();
        score_ += GameConfig::LevelFiveMergeBonus;
    } else {
        board_[ay][ax]->level = level + 1;
        board_[by][bx].reset();
        score_ += (level + 1) * GameConfig::CatMergeScoreMultiplier;
    }
}
