#pragma once

#include <QPixmap>

#include <QMetaType>

#include <SCRect.h>
#include <Size.h>

class Pixmap : public QPixmap
{
public: // ctors
    Pixmap(const QImage &aQImage);

public: // const
    Size size() const;
    SCRect rect() const;

public: // QMetaType
    Pixmap() = default;
    ~Pixmap() = default;
    Pixmap(const Pixmap &) = default;
    Pixmap &operator=(const Pixmap &) = default;
    Pixmap & it() { return *this; }
    const Pixmap & it() const { return *this; }
};

Q_DECLARE_METATYPE(Pixmap);



