#pragma once

#include "../core/Pet.h"
#include <QHash>
#include <QPainter>
#include <QPixmap>

class PetRenderer {
public:
    void draw(QPainter &painter, const QRect &rect, const Pet &pet);

private:
    QHash<QString, QPixmap> imageCache_;
    QPixmap loadImage(const Pet &pet);
};
