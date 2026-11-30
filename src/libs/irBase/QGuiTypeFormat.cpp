#include "QGuiTypeFormat.h"

#include <QImage>

static QString qiFormatName(const QImage::Format qif)
{
    QString result = QString("Unknown: %1").arg(int(qif));
    switch (qif)
    {

    };
    return result;
}

void QGuiTypeFormat::registerQGui()
{
    registerFunction(QMetaType::QBitArray, &formatImage);
    registerFunction(QMetaType::QPoint, &formatPoint);
    registerFunction(QMetaType::QSize, &formatSize);

}

AText QGuiTypeFormat::formatImage(const QVariant &aVar)
{
    QImage tImage = aVar.value<QImage>();
    return QString("Image: size(W%1,H%2) format(%3 #%4)")
        .arg(tImage.width())
        .arg(tImage.height())
        .arg(qiFormatName(tImage.format()))
        .arg(tImage.format());
}

AText QGuiTypeFormat::formatPoint(const QVariant &aVar)
{
    const QPoint cPt = aVar.toPoint();
    return QString("Point(X%1,Y%2)").arg(cPt.x()).arg(cPt.y());
}

AText QGuiTypeFormat::formatSize(const QVariant &aVar)
{
    const QSize cSz = aVar.toSize();
    return QString("Size(H%1,W%2)").arg(cSz.height()).arg(cSz.width());
}

