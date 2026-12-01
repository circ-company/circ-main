#pragma once

#include <AText.h>
#include <Label.h>

#include <QColor>
#include <QList>
#include <QPixmap>

#include <Image.h>
#include <Size.h>
#include <Types.h>

class FaceWidget : public Label
{
    Q_OBJECT
public: // types
    enum State : BYTE
    {
        $null       = 0,
        Scaled,
        Detect,
        Locate,
        Normal,
        Recon,
        $max
    };

public: // ctors
    FaceWidget(QWidget *parent=nullptr);
    FaceWidget(const Image &aInputImage,
               QWidget *parent=nullptr);

public slots:

signals:

public: // const
    const Size baseSize() const;
    QColor baseColor() const;
    bool isDummy() const;
    bool notDummy() const;


public: // non-const
    void show(const State aState);
    void dummy(const Index ix=-1);

private:
    bool mDummy=false;
    QList<Image> mImageStateList;
    QColor mBaseColor=Qt::blue;
    QList<QColor> mBaseColors;
};

inline const Size FaceWidget::baseSize() const { return Size(128); }
inline QColor FaceWidget::baseColor() const { return mBaseColor; }
inline bool FaceWidget::isDummy() const { return mDummy; }
inline bool FaceWidget::notDummy() const { return ! isDummy(); }
