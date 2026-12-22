#include "GameWidget.h"
#include "../core/GameConfig.h"
#include <QKeyEvent>
#include <QPainter>

#include "controller/GameController.h"


GameWidget::GameWidget(QWidget *parent) : QWidget(parent) {
    setFocusPolicy(Qt::StrongFocus);
}

void GameWidget::setModel(const GameModel *model) { model_ = model; update(); }
void GameWidget::setInvertedGravity(bool inverted) {
    invertedGravity_ = inverted;
    update();
}

void GameWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QColor("#101827"));
    if (!model_) return;
    p.setPen(Qt::white);
    p.setFont(QFont("Arial", 20, QFont::Bold));
    p.drawText(QRect(0, 8, width(), 32), Qt::AlignCenter, QStringLiteral("КОТЫ И ПОПУГАИ"));
    p.setFont(QFont("Arial", 12));
    p.drawText(24, 66, QStringLiteral("Счёт: %1").arg(model_->score()));
    p.drawText(QRect(130, 48, width() - 260, 28), Qt::AlignCenter,
               QStringLiteral("%1 — ускорить падение   Пробел — сбросить")
                   .arg(invertedGravity_ ? QStringLiteral("↑") : QStringLiteral("↓")));

    // Compact arrow-key diagram; a key stays highlighted while it is held.
    const int keySize = 25;
    const int keyGap = 3;
    const int keysX = width() - (keySize * 3 + keyGap * 2) - 14;
    const int keysY = 42;
    const auto drawKey = [&p, this, keySize](int key, const QRect &r, const QString &label) {
        const bool active = pressedKeys_.contains(key);
        p.setPen(active ? QColor("#86efac") : QColor("#64748b"));
        p.setBrush(active ? QColor("#16a34a") : QColor("#263449"));
        p.drawRoundedRect(r, 5, 5);
        p.setPen(active ? Qt::white : QColor("#cbd5e1"));
        p.setFont(QFont("Arial", 15, QFont::Bold));
        p.drawText(r, Qt::AlignCenter, label);
    };
    drawKey(Qt::Key_Up, QRect(keysX + keySize + keyGap, keysY, keySize, keySize), QStringLiteral("↑"));
    drawKey(Qt::Key_Left, QRect(keysX, keysY + keySize + keyGap, keySize, keySize), QStringLiteral("←"));
    drawKey(Qt::Key_Down, QRect(keysX + keySize + keyGap, keysY + keySize + keyGap, keySize, keySize), QStringLiteral("↓"));
    drawKey(Qt::Key_Right, QRect(keysX + (keySize + keyGap) * 2, keysY + keySize + keyGap, keySize, keySize), QStringLiteral("→"));

    const int cell = 64, left = (width() - cell * GameConfig::Columns) / 2, top = 112;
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
    p.drawText(QRect(0, 450, width(), 30), Qt::AlignCenter,
               QStringLiteral("Коты 1–4 объединяются; два кота 5-го уровня исчезают за бонус."));
    p.drawText(QRect(0, 476, width(), 30), Qt::AlignCenter,
               QStringLiteral("Кот 5-го уровня и попугай исчезают. Шанс попугая: 10% / 25% с котом 5."));
    if (model_->isOver()) {
        const int overlayWidth = qMin(430, width() - 30);
        const int overlayX = (width() - overlayWidth) / 2;
        p.fillRect(QRect(overlayX, 260, overlayWidth, 110), QColor(10, 18, 30, 225));
        p.setPen(QColor("#fb7185")); p.setFont(QFont("Arial", 24, QFont::Bold));
        p.drawText(QRect(overlayX, 270, overlayWidth, 45), Qt::AlignCenter, QStringLiteral("Игра окончена"));
        p.setPen(Qt::white); p.setFont(QFont("Arial", 13));
        p.drawText(QRect(overlayX, 315, overlayWidth, 35), Qt::AlignCenter, QStringLiteral("Нажмите R, чтобы начать заново"));
    }
}

void GameWidget::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Right ||
        event->key() == Qt::Key_Up || event->key() == Qt::Key_Down) {
        if (!pressedKeys_.contains(event->key())) {
            pressedKeys_.insert(event->key());
            update();
        }
    }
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
void GameWidget::keyReleaseEvent(QKeyEvent *event) {
    if (pressedKeys_.remove(event->key()) > 0) update();
    QWidget::keyReleaseEvent(event);
}
void GameWidget::focusInEvent(QFocusEvent *event) {
    QWidget::focusInEvent(event);
    emit focusEntered();
}

void GameWidget::focusOutEvent(QFocusEvent *event) {
    QWidget::focusOutEvent(event);
    if (!pressedKeys_.isEmpty()) {
        pressedKeys_.clear();
        update();
    }
    emit focusLeft();
}
