#pragma once

#include "../model/GameModel.h"
#include "PetRenderer.h"
#include <QWidget>

class GameWidget final : public QWidget {
    Q_OBJECT
public:
    explicit GameWidget(QWidget *parent = nullptr);
    void setModel(const GameModel *model);


signals:
    void leftKeyPressed();
    void rightKeyPressed();
    void downKeyPressed();
    void upKeyPressed();
    void hardDropPressed();
    void restartPressed();
    void focusEntered();
    void focusLeft();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
    const GameModel *model_ = nullptr;
    PetRenderer petRenderer_;
};
