#pragma once
#include "viewer/GameWidget.h"

class ControlStrategy {
public:
    virtual ~ControlStrategy() = default;
    virtual int horizontalDelta(int pressedDirection) const = 0;
};

class NormalControlStrategy final : public ControlStrategy {
public:
    int horizontalDelta(int direction) const override { return direction; }
};

class InvertedControlStrategy final : public ControlStrategy {
public:
    int horizontalDelta(int direction) const override { return -direction; }
    };
