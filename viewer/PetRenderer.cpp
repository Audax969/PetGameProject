#include "PetRenderer.h"
#include <QCoreApplication>
#include <QFile>
#include <QPainterPath>
#include <QSvgRenderer>

QPixmap PetRenderer::loadImage(const Pet &pet) {
    const QString name = pet.type == PetType::Cat
        ? QStringLiteral("cats/cat_%1").arg(pet.level)
        : QStringLiteral("parrots/parrot");
    QString path = QCoreApplication::applicationDirPath() + QStringLiteral("/../Resources/assets/") + name + QStringLiteral(".svg");
    if (!QFile::exists(path)) path.chop(4), path += QStringLiteral(".png");
#ifdef PETGAME_ASSET_SOURCE_DIR
    if (!QFile::exists(path)) {
        path = QStringLiteral(PETGAME_ASSET_SOURCE_DIR) + QLatin1Char('/') + name + QStringLiteral(".svg");
        if (!QFile::exists(path)) path.chop(4), path += QStringLiteral(".png");
    }
#endif
    if (path.endsWith(QStringLiteral(".svg"), Qt::CaseInsensitive)) {
        QSvgRenderer renderer(path);
        if (!renderer.isValid()) return {};
        QPixmap image(128, 128);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        renderer.render(&painter);
        return image;
    }
    QPixmap image;
    image.load(path);
    return image;
}

void PetRenderer::draw(QPainter &painter, const QRect &rect, const Pet &pet) {
    const QColor color = pet.type == PetType::Cat ? QColor("#f6ad55") : QColor("#55c7a5");
    painter.save();
    painter.setPen(QPen(color.lighter(130), 2));
    painter.setBrush(color);
    painter.drawRoundedRect(rect, 10, 10);

    const QString key = (pet.type == PetType::Cat ? QStringLiteral("cat_%1").arg(pet.level) : QStringLiteral("parrot"));
    if (!imageCache_.contains(key)) imageCache_.insert(key, loadImage(pet));
    const QPixmap &image = imageCache_[key];
    if (!image.isNull()) {
        QPainterPath clip;
        clip.addRoundedRect(rect, 10, 10);
        painter.setClipPath(clip);
        painter.drawPixmap(rect, image);
        painter.setClipping(false);
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 13, QFont::Bold));
        painter.drawText(rect.adjusted(0, 0, -5, -5), Qt::AlignRight | Qt::AlignBottom,
                         pet.type == PetType::Cat ? QString::number(pet.level) : QString());
    } else {
        painter.setPen(QColor("#18212e"));
        painter.setFont(QFont("Arial", pet.type == PetType::Cat ? 17 : 14, QFont::Bold));
        painter.drawText(rect.adjusted(2, 2, -2, -2), Qt::AlignCenter,
                         pet.type == PetType::Cat ? QStringLiteral("КОТ\n%1").arg(pet.level) : QStringLiteral("ПОПУГАЙ"));
    }
    painter.restore();
}
