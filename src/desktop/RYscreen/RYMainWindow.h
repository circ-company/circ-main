#pragma once

#include <QMainWindow>

#include <QList>
#include <QMap>
class QHBoxLayout;

#include <Image.h>
#include <Size.h>
#include <Triple.h>
#include <Types.h>
class Uid;

#include "ryFaceGrid.h"
class RYApplication;
class ryTaskBar;
class FaceWidget;

class RYMainWindow : public QMainWindow
{
    Q_OBJECT
public: // types
    typedef Triple<Index> TripIx;
    typedef QMap<Milliseconds, Uid>  OldestMap;
    typedef OldestMap::Iterator OldestIterator;

public: // ctors
    RYMainWindow(RYApplication *parent);

public slots:
    void run();
    void initialize();
    void setup();
    void ready();
    void clear(const Uid &aUid);
    void start(const Uid &aUid);
    void took(const Image &aImage);
    void show(const Uid &aUid, FaceWidget * pFace);


signals:
    void running();
    void initialized();
    void setuped();
    void readied();

public: // const
    const Size screenSize() const;
    const Size faceSize() const;
    Count rows() const;
    Count cols() const;
    bool contains(const Uid &aUid) const;
    Index row(const Uid &aUid) const;

public: // non-const
    Index makeAvailableRow(const Uid &aUid);

public: // pointers
    QHBoxLayout * layout();
    ryTaskBar * taskBar();
    ryFaceGrid * faceGrid() const;

private:
    const Size cmScreenSize=Size(1340, 800);
    const Size cmFaceSize=Size(128);
    QHBoxLayout * mpBoxLayout=nullptr;
    QWidget * mpMainWidget=nullptr;
    ryTaskBar * mpTaskBar=nullptr;
    ryFaceGrid * mpFaceGrid=nullptr;
    QList<Uid> mRowUidList;
    QList<TripIx> mRowTripIxList;
    OldestMap mOldestUidMap;
};

inline const Size RYMainWindow::screenSize() const  { return cmScreenSize; }
inline const Size RYMainWindow::faceSize() const { return cmFaceSize; }
inline Count RYMainWindow::rows() const { return faceGrid()->gridSize().rows(); }
inline Count RYMainWindow::cols() const { return faceGrid()->gridSize().cols(); }
inline QHBoxLayout *RYMainWindow::layout() {  Q_CHECK_PTR(mpBoxLayout); return mpBoxLayout; }
inline ryTaskBar *RYMainWindow::taskBar() {  Q_CHECK_PTR(mpTaskBar); return mpTaskBar; }
inline ryFaceGrid *RYMainWindow::faceGrid() const { Q_CHECK_PTR(mpFaceGrid); return mpFaceGrid; }
