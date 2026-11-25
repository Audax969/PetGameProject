#include "GameWidget.h"
#include "../core/GameConfig.h"
#include <QKeyEvent>
#include <QPainter>

#include "controller/GameController.h"


GameWidget::GameWidget(QWidget *parent) : QWidget(parent) {
    setFocusPolicy(Qt::StrongFocus);
}

void GameWidget::setModel(const GameModel *model) { model_ = model; update(); }

void GameWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QColor("#101827"));
    if (!model_) return;
    p.setPen(Qt::white);
    p.setFont(QFont("Arial", 20, QFont::Bold));
    p.drawText(QRect(20, 12, 460, 32), Qt::AlignCenter, QStringLiteral("КОТЫ И ПОПУГАИ"));
    p.setFont(QFont("Arial", 12));
    p.drawText(24, 66, QStringLiteral("Счёт: %1").arg(model_->score()));
    p.drawText(180, 66, QStringLiteral("← → двигать / сливать   ↓ быстрее   Пробел — сбросить"));

    const int cell = 64, left = (width() - cell * GameConfig::Columns) / 2, top = 92;
    for (int y = 0; y < GameConfig::Rows; ++y) for (int x = 0; x < GameConfig::Columns; ++x) {
        const QRect r(left + x * cell + 2, top + y * cell + 2, cell - 4, cell - 4);
        p.setPen(QColor("#344256")); p.setBrush(QColor("#1b2738")); p.drawRoundedRect(r, 7, 7);
        if (model_->board()[y][x]) petRenderer_.draw(p, r, *model_->board()[y][x]);
    }
    if (!model_->isOver()) {
        const QRect r(left + model_->activeX() * cell + 2, top + model_->activeY() * cell + 2, cell - 4, cell - 4);
        petRenderer_.draw(p, r, model_->activePet());
    }
    p.setPen(QColor("#cbd5e1")); p.setFont(QFont("Arial", 11));
    p.drawText(QRect(15, 482, 470, 30), Qt::AlignCenter,
               QStringLiteral("Коты 1–4 объединяются; два кота 5-го уровня исчезают за бонус."));
    p.drawText(QRect(15, 508, 470, 30), Qt::AlignCenter,
               QStringLiteral("Кот 5-го уровня и попугай исчезают. Шанс попугая: 10% / 25% с котом 5."));
    if (model_->isOver()) {
        p.fillRect(QRect(35, 260, 430, 110), QColor(10, 18, 30, 225));
        p.setPen(QColor("#fb7185")); p.setFont(QFont("Arial", 24, QFont::Bold));
        p.drawText(QRect(35, 270, 430, 45), Qt::AlignCenter, QStringLiteral("Игра окончена"));
        p.setPen(Qt::white); p.setFont(QFont("Arial", 13));
        p.drawText(QRect(35, 315, 430, 35), Qt::AlignCenter, QStringLiteral("Нажмите R, чтобы начать заново"));
    }
}

void GameWidget::keyPressEvent(QKeyEvent *event) {
    const QString text = event->text();
    if (event->key() == Qt::Key_R || text == QStringLiteral("к") || text == QStringLiteral("К")) {
        emit restartPressed();
    } else if (event->key() == Qt::Key_Left) {
        emit leftKeyPressed();
    } else if (event->key() == Qt::Key_Right) {
        emit rightKeyPressed();
    } else if (event->key() == Qt::Key_Down) {
        emit downKeyPressed();
    } else if (event->key() == Qt::Key_Space) {
        emit hardDropPressed();
    }
    else if (event->key() == Qt::Key_Up ) {
        emit upKeyPressed();
    }
}
void GameWidget::focusInEvent(QFocusEvent *event) {
    QWidget::focusInEvent(event);
    emit focusEntered();
}

void GameWidget::focusOutEvent(QFocusEvent *event) {
    QWidget::focusOutEvent(event);
    emit focusLeft();
}
