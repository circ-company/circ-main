#pragma once

#include <QList>
#include <QSize>

#include <Types.h>

#include "Point.h"
class Aspect;

class Size : public QSize
{
public: // types
    typedef QList<Size> List;

public: // ctors
    Size(const bool null=true);
    Size(const QSize other);
    Size(const int w, const int h);
    Size(const int dim);
    Size(const int dim, const Aspect aspect);
    Size(QString aRowColString);
    Size(const Size &other);
    Size(const Size outside, const Aspect aspect);

public: // const
    WORDF widthF() const;
    WORDF heightF() const;
    int minDim() const;
    int maxDim() const;
    Count rows() const;
    Count cols() const;
    unsigned area() const;
    bool isValidIndex(const int index) const;
    Aspect aspect() const;
    Point center() const;
    Size reversed() const;
    int index(const Point pt) const;
    Point position(const int index) const;
    bool less(const Size &rhs) const;
    Size multiplied(const Size &rhs) const;
    bool isEqualAspect(const Size &rhs) const;
    Size expanded(const Size sz) const;
    Size expanded(const signed int i) const;
    Size trimmed(const unsigned modulo) const;
    Size scaled(const unsigned u) const;
    Size scaled(const qreal f) const;
    qreal scaleToF(const Size &rhs) const;
    Size unioned(const Size &rhs) const;
    Size intersected(const Size &rhs) const;
    QSize toQSize() const;
    QSize operator () () const;
    QString toString() const;
    operator QString () const;
    bool operator < (const Size &rhs) const;
    Size operator | (const Size &rhs) const;
    Size operator & (const Size &rhs) const;
    Size operator & (const unsigned modulo) const;
    Size operator * (const unsigned u) const;
    Size operator * (const qreal f) const;
    Size operator * (const Size rhs) const;
    Size operator + (const unsigned u) const;

public: // non-const
    Size set(const bool null=true);
    Size set(const int w, const int h);
    Size set(const int dim);
    Size set(const int dim, const Aspect aspect);
    Size set(QString aRowColString);
    Size set(const Size other);
    Size set(const Size outside, const Aspect aspect);
    Size expand(const signed i);
    Size unionWith(const Size &rhs);
    Size intersectedWith(const Size &rhs);
    Size operator += (const signed i);
    Size operator |= (const Size &rhs);
    Size operator &= (const Size &rhs);
    Size operator = (const Size &rhs);

private: // pointer
    Size it() const;
    Size & it();
};

inline WORDF Size::widthF() const { return width(); }
inline WORDF Size::heightF() const { return height(); }
inline int Size::minDim() const { return qMin(width(), height()); }
inline int Size::maxDim() const { return qMax(width(), height()); }
inline Count Size::rows() const { return height(); }
inline Count Size::cols() const { return width(); }
inline Size Size::reversed() const { return Size(height(), width()); }
inline QSize Size::operator ()() const { return toQSize(); }
inline Size::operator QString() const { return toString(); }
inline bool Size::operator <(const Size &rhs) const { return less(rhs); }
inline Size Size::operator |(const Size &rhs) const { return unioned(rhs); }
inline Size Size::operator &(const Size &rhs) const { return intersected(rhs); }
inline Size Size::operator *(const unsigned int u) const { return scaled(u); }
inline Size Size::operator &(const unsigned int modulo) const { return trimmed(modulo); }
inline Size Size::operator *(const qreal f) const { return scaled(f); }
inline Size Size::operator * (const Size rhs) const { return multiplied(rhs); }
inline Size Size::operator +(const unsigned int u) const { return expanded(u); }
inline Size Size::set(const bool null) { it() = Size(null); return it(); }
inline Size Size::set(const int dim) { it() = Size(dim); return it(); }
inline Size Size::set(const Size other) { it() = Size(other); return it(); }
inline Size Size::operator +=(const signed int i) { return expand(i); }
inline Size Size::operator |=(const Size &rhs) { return unionWith(rhs); }
inline Size Size::operator &=(const Size &rhs) { return intersectedWith(rhs); }
inline Size Size::it() const  { return *this; }
inline Size &Size::it() { return *this; }

