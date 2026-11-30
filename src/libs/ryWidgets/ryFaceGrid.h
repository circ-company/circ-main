#pragma once

#include <QWidget>

class QGridLayout;

#include <ColorWheel.h>
#include <Label.h>
#include <Size.h>
#include <Triple.h>
#include <Uid.h>
class FaceWidget;

class ryFaceGrid : public QWidget
{
public: // types
    typedef Triple<Index> TripIx;

public: // ctors
    ryFaceGrid(QWidget *parent = nullptr);

public slots: // non-const
    void run();
    void initialize();
    void setup();
    void ready();

signals:
    void running();
    void initialized();
    void setuped();
    void readied();

public: // const
    const Size gridSize() const;
    Point gridPoint(const Index aGridIx) const;
    bool contains(const Uid aUid) const;
    TripIx tripix(const Uid aUid) const;

public: // non-const
    void clear(const Uid aUid);
    void set(const Uid aUid, const TripIx tix);
    void set(const Uid aUid, FaceWidget * pFace);
    void set(const Index aGridIx, FaceWidget * pFace);
    void set(const Point aGridPt, FaceWidget * pFace);

public: // static

public: // pointers
    QGridLayout * layout();

private:
    QGridLayout * mpLayout=nullptr;
    QMap<Uid, TripIx> mUidTripIxMap;
};

inline const Size ryFaceGrid::gridSize() const { return Size(10, 6); }
inline QGridLayout *ryFaceGrid::layout() { Q_CHECK_PTR(mpLayout); return mpLayout; }
