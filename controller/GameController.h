#pragma once

#include "../core/ControlStrategy.h"
#include "../model/GameModel.h"
#include "../viewer/GameWidget.h"
#include <QObject>
#include <QTimer>
#include <memory>

class GameController final : public QObject {
    Q_OBJECT
public:
    GameController(GameModel &model, GameWidget &view, QObject *parent = nullptr);
    bool strategy = false;
    bool strategygrav = false;
    bool upKey = false;
    void keyIsUp();
    void keyIsDown();


public slots:
    void setInvertedControls(bool inverted);
    void setManualPaused(bool paused);
    void pause();
    void resume();
    void setInvertedGravity(bool Gravity);


signals:
    void manualPauseChanged(bool paused);

private slots:
    void moveLeft();
    void moveRight();
  void ignore();
    void softDrop();
    void hardDrop();
    void restart();
    void updateGame();

private:
    GameModel &model_;
    GameWidget &view_;
    QTimer timer_;
    std::unique_ptr<ControlStrategy> controlStrategy_;
    std::unique_ptr<GravityStrategy> gravityStrategy_;
    bool focusPaused_ = false;
    bool manualPaused_ = false;
    void moveByInput(int direction);
    void refresh();
    void updateTimerState();
};
