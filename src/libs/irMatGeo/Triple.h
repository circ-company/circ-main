/*! @file Triple.h Template for three element tuple.
 */
#pragma once

#include <QString>

#include <Log.h>

template <typename T> class Triple
{
public: // ctors
    Triple() : mTriple{0,0,0} {;}
    Triple(const T aUpperT)
        : mTriple({0, 0, aUpperT}) {;}
    Triple(const T aLowerT, const T aUpperT)
        : mTriple({aLowerT, aLowerT, aUpperT})
        { EXPECTLE(aLowerT, aUpperT); }
    Triple(const T aLowerT, const T aInitialT, const T aUpperT)
        : mTriple({aLowerT, aInitialT, aUpperT})
        { EXPECTLE(aLowerT, aInitialT);  EXPECTLE(aInitialT, aUpperT); }

public: // const
    T lower() const { return mTriple[0]; }
    T current() const { return mTriple[1]; }
    T upper() const { return mTriple[2]; }
    bool isEmpty() const { return mTriple[0] == mTriple[2]; }
    QString toString() const { return QString("%1,%2,%3")
                .arg(lower()).arg(current()).arg(upper()); }

public: // non-const
    T current(const T t) { EXPECTLE(lower(), t); EXPECTLE(t, upper()); return mTriple[1] = t; }
    T decrement() { return mTriple[1] = (mTriple[0] == mTriple[1]) ? mTriple[2] : mTriple[1]--; }
    T increment() { return mTriple[1] = (mTriple[1] == mTriple[2]) ? mTriple[0] : mTriple[1]++; }
    T operator -- () { return decrement(); }
    T operator ++ () { return increment(); }

private:
    T mTriple[3];
};