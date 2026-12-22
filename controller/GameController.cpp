#include "GameController.h"
#include "../core/GameConfig.h"
void GameController::ignore() {
    const bool softDropUsesUp = strategy != strategygrav;
    if (upKey == softDropUsesUp) softDrop();
}

void GameController::keyIsUp() {
   upKey = true;
    ignore();
};
void GameController::keyIsDown() {
    upKey = false;
    ignore();
};

GameController::GameController(GameModel &model, GameWidget &view, QObject *parent)
    : QObject(parent), model_(model), view_(view),
      controlStrategy_(std::make_unique<NormalControlStrategy>()) {
    connect(&view_, &GameWidget::leftKeyPressed, this, &GameController::moveLeft);
    connect(&view_, &GameWidget::rightKeyPressed, this, &GameController::moveRight);
    connect(&view_, &GameWidget::downKeyPressed, this, &GameController::keyIsDown);
    connect(&view_, &GameWidget::upKeyPressed, this, &GameController::keyIsUp);
    connect(&view_, &GameWidget::hardDropPressed, this, &GameController::hardDrop);
    connect(&view_, &GameWidget::restartPressed, this, &GameController::restart);
    connect(&view_, &GameWidget::focusLeft, this, &GameController::pause);
    connect(&view_, &GameWidget::focusEntered, this, &GameController::resume);
    connect(&timer_, &QTimer::timeout, this, &GameController::updateGame);
    timer_.setInterval(GameConfig::GravityIntervalMs);
    timer_.start();
}

void GameController::setInvertedControls(bool inverted) {
    if (inverted) {
        controlStrategy_ = std::make_unique<InvertedControlStrategy>();
    strategy = true;
    }
    else {
        controlStrategy_ = std::make_unique<NormalControlStrategy>();
        strategy = false;
    }


}
void GameController::setInvertedGravity(bool Gravity) {
    if (Gravity) {
        gravityStrategy_ =
            std::make_unique<InvertedDirectionControlStrategy>();

        strategygrav = true;
    }
    else {
        gravityStrategy_ =
            std::make_unique<NormalDirectionControlStrategy>();

        strategygrav = false;
    }

    model_.setGravity(
        gravityStrategy_->getKtick(),
        gravityStrategy_->getBegin()
    );
    view_.setInvertedGravity(Gravity);

    refresh();
}
void GameController::setManualPaused(bool paused) {
    manualPaused_ = paused;
    updateTimerState();
}

void GameController::pause() {
    focusPaused_ = true;
    updateTimerState();
}

void GameController::resume() {
    focusPaused_ = false;
    updateTimerState();
}

void GameController::moveLeft() { if (!focusPaused_ && !manualPaused_) moveByInput(-1); }
void GameController::moveRight() { if (!focusPaused_ && !manualPaused_) moveByInput(1); }
void GameController::softDrop() { if (!focusPaused_ && !manualPaused_) { model_.tick(); refresh(); } }
void GameController::hardDrop() { if (!focusPaused_ && !manualPaused_) { model_.hardDrop(); refresh(); } }
void GameController::restart() {
    model_.reset();
    manualPaused_ = false;
    emit manualPauseChanged(false);
    updateTimerState();
    refresh();
}

void GameController::updateGame() {
    model_.tick();
    if (model_.isOver()) timer_.stop();
    refresh();
}

void GameController::moveByInput(int direction) {
    model_.move(controlStrategy_->horizontalDelta(direction));
    refresh();
}

void GameController::updateTimerState() {
    if (focusPaused_ || manualPaused_ || model_.isOver()) timer_.stop();
    else if (!timer_.isActive()) timer_.start();
}

void GameController::refresh() {
    updateTimerState();
    view_.update();
}
