#pragma once

#include "../core/GameConfig.h"
#include "../core/Pet.h"
#include <array>
#include <optional>

class GameModel {
public:
    using Board = std::array<std::array<std::optional<Pet>, GameConfig::Columns>, GameConfig::Rows>;
    void setGravity(int direction, int start);
    GameModel();
    void reset();
    void move(int dx);
    void tick();
    void hardDrop();
    int ktick = 1;
    int begin = 0;
    const Board &board() const;
    int activeX() const;
    int activeY() const;
    const Pet &activePet() const;
    int score() const;
    bool isOver() const;

private:
    Board board_{};
    Pet active_{PetType::Cat, 1};
    int x_ = GameConfig::Columns / 2;
    int y_ = 0;
    int score_ = 0;
    bool over_ = false;

    bool occupied(int x, int y) const;
    bool hasLevelFiveCat() const;
    void spawn();
    void settle();
    bool mergeWith(int x, int y);
    bool inside(int x, int y) const;
    bool resolveAt(int x, int y);
    void applyGravity();
    void stabilizeBoard();
    void mergeClosestCats();
};
