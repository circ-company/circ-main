#include "FaceWidget.h"

#include <QList>
#include <QPainter>
#include <QPainterPath>

#include <Log.h>
#include <Point.h>
#include <SCRect.h>
#include <Size.h>
#include <Types.h>

QMap<FaceWidget::UidState, Image> FaceWidget::smFaceUidStateImageMap;

FaceWidget::FaceWidget(QWidget *parent)
    : Label(parent)
    , mDummy(false)
{
    if (mBaseColors.isEmpty())
    {
<<<<<<< HEAD
<<<<<<< HEAD
        mBaseColors = QList<QColor>() << Qt::blue << Qt::cyan << Qt::darkCyan
                                      << QColor(127, 0, 255) << QColor(127, 127, 255)
                                      << QColor(0, 127, 255) << QColor(127, 255, 255);
=======
        mBaseColors = QList<QColor>() << Qt::blue << Qt::darkBlue << Qt::cyan << Qt::darkCyan
                                      << QColor(127, 0, 255) << QColor(127, 127, 255)
                                      << QColor(0, 127, 255);
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
        mBaseColors = QList<QColor>() << Qt::blue << Qt::cyan << Qt::darkCyan
                                      << QColor(127, 0, 255) << QColor(127, 127, 255)
                                      << QColor(0, 127, 255) << QColor(127, 255, 255);
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
        mBaseColor = mBaseColors.first();
    }
}

FaceWidget::FaceWidget(const Image &aInputImage,
                       QWidget *parent)
    : Label(parent)
    , mDummy(false)
{
    mImageStateList.fill(Image(), $max);
    mImageStateList[$null] = aInputImage;
    show(Scaled);
}

<<<<<<< HEAD
<<<<<<< HEAD
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
void FaceWidget::set(const State aState, const Image aImage)
{
    FNENTER();
    FNARG(aState, int);
    FNARG(aImage.id().toString(), QString);
    DUMPVAR(aImage.uid().tail());
    const State cState = validateState(aState);
    WEXPECTNE($null, cState);
    WEXPECTIS(aImage.notNull());
    WEXPECTIS(mImageStateList[cState].isNull());
    WEXPECTEQ(baseSize(), aImage.size());
    if ($null != cState && aImage.notNull())
    {
        mImageStateList[cState] = aImage;
        smFaceUidStateImageMap.insert(
            UidState(aImage.uid(), cState), aImage);
    }
    FNRTNVOID();
}

<<<<<<< HEAD
=======
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
void FaceWidget::show(const State aState)
{
    FNENTER();
    FNARG(aState, int);
<<<<<<< HEAD
<<<<<<< HEAD
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    const State cState = validateState(aState);
    WEXPECTNE($null, cState);
    WEXPECTNOT(mImageStateList[cState].isNull());
    if ($null != cState && mImageStateList[cState].notNull())
        Label::setPixmap(mImageStateList[cState].pixmap());
<<<<<<< HEAD
=======

>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    FNRTNVOID();
}

void FaceWidget::dummy(const Index ix)
{
    FNENTER();
    FNARG(ix, Index);
    const QColor cColor = (ix < 0) ? baseColor() : mBaseColors[ix % mBaseColors.count()];
    QPixmap tPixmap(baseSize());
    tPixmap.fill(cColor.lighter(130));
    QPainter tPainter(&tPixmap);
    QPainterPath tPath;
    tPath.moveTo(0, 127); tPath.lineTo(63, 63); tPath.lineTo(127, 127); tPath.closeSubpath();
    tPainter.setBrush(cColor.darker(150));
    tPainter.drawPath(tPath);
    tPainter.setBrush(cColor);
    tPainter.drawEllipse(SCRect(Size(64), Point(63, 63)));
    tPainter.end();
    setPixmap(tPixmap);
    mDummy = true;
    FNRTNVOID();
}
