#pragma once
#include "viewer/GameWidget.h"


enum class ControlStrategyType {
    Normal,
    Inverted,
};
class ControlStrategy {
public:
    virtual ~ControlStrategy() = default;
    virtual int horizontalDelta(int pressedDirection) const = 0;
    virtual ControlStrategyType getControlStrategyType() const = 0;

};

class NormalControlStrategy final : public ControlStrategy {
public:
    int horizontalDelta(int direction) const override { return direction; }
    ControlStrategyType getControlStrategyType() const override { return ControlStrategyType::Normal; }
};

class InvertedControlStrategy final : public ControlStrategy {
public:
    int horizontalDelta(int direction) const override { return -direction; }
    ControlStrategyType getControlStrategyType() const override { return ControlStrategyType::Inverted; }
    };

class GravityStrategy {
public:
    virtual ~GravityStrategy() = default;

    virtual int getKtick() const = 0;
    virtual int getBegin() const = 0;
};

class NormalDirectionControlStrategy final : public GravityStrategy {
public:
    int getKtick() const override { return 1; }
    int getBegin() const override { return 0; }
};

class InvertedDirectionControlStrategy final : public GravityStrategy {
public:
    int getKtick() const override { return -1; }
    int getBegin() const override { return GameConfig::Rows - 1; }
};