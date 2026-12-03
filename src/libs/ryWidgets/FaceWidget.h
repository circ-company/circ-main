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
<<<<<<< HEAD
<<<<<<< HEAD
    typedef QPair<Uid, State> UidState;
=======
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
    typedef QPair<Uid, State> UidState;
>>>>>>> 4e13dff (Refactor FaceWidget & others.)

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
<<<<<<< HEAD
<<<<<<< HEAD
    void set(const State aState, const Image aImage);
=======
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
    void set(const State aState, const Image aImage);
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    void show(const State aState);
    void dummy(const Index ix=-1);

public: // static
    State validateState(const State aState);

private:
    bool mDummy=false;
    QList<Image> mImageStateList;
    QColor mBaseColor=Qt::blue;
    QList<QColor> mBaseColors;
    static QMap<UidState, Image> smFaceUidStateImageMap;
};

inline const Size FaceWidget::baseSize() const { return Size(128); }
inline QColor FaceWidget::baseColor() const { return mBaseColor; }
inline bool FaceWidget::isDummy() const { return mDummy; }
inline bool FaceWidget::notDummy() const { return ! isDummy(); }
inline FaceWidget::State FaceWidget::validateState(const State aState)
{ return (aState > $null && aState < $max) ? aState : $null; }
