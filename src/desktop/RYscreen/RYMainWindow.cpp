#include "RYMainWindow.h"

#include <QTimer>
#include <QHBoxLayout>

#include <Log.h>
#include <MillisecondTime.h>

#include <FaceWidget.h>
#include <ryFaceGrid.h>
#include <ryTaskBar.h>

#include "RYApplication.h"

RYMainWindow::RYMainWindow(RYApplication *parent)
    : QMainWindow(nullptr)
{
    Q_UNUSED(parent);
    FNENTER();
    setObjectName("RYMainWindow");
    resize(screenSize());
    connect(this, &RYMainWindow::running, this, &RYMainWindow::initialize);
    connect(this, &RYMainWindow::initialized, this, &RYMainWindow::setup);
    connect(this, &RYMainWindow::setuped, this, &RYMainWindow::ready);
    FNRTNVOID();
    QTimer::singleShot(10, this, &RYMainWindow::run);
}


void RYMainWindow::run()
{
    FNENTER();
    FNEMIT(running);
    FNRTNVOID();
    emit running();
}

void RYMainWindow::initialize()
{
    FNENTER();
    mpMainWidget = new QWidget(this);
    mpBoxLayout = new QHBoxLayout;
    mpTaskBar = new ryTaskBar(this);
    mpFaceGrid = new ryFaceGrid(this);
    Q_CHECK_PTR(mpMainWidget);
    Q_CHECK_PTR(mpBoxLayout);
    Q_CHECK_PTR(mpTaskBar);
    Q_CHECK_PTR(mpFaceGrid);
    taskBar()->initialize();
    faceGrid()->initialize();
    Uid tMaxUid;
    tMaxUid.maxify();
    TripIx tRowTripIx(cols());
    mRowUidList.fill(tMaxUid, rows());
    mRowTripIxList.fill(tRowTripIx, rows());
    for (Index row = 0; row < Index(faceGrid()->gridSize().rows()); ++row)
        mOldestUidMap.insert(row, tMaxUid);
    FNEMIT(initialized);
    FNRTNVOID();
    emit initialized();
}

void RYMainWindow::setup()
{
    FNENTER();
    taskBar()->setup();
    faceGrid()->setup();
    layout()->addWidget(taskBar());
    layout()->addWidget(faceGrid());
    Q_CHECK_PTR(mpMainWidget);
    mpMainWidget->setLayout(layout());
    setCentralWidget(mpMainWidget);
    showNormal();
    FNEMIT(setuped);
    FNRTNVOID();
    emit setuped();
}

void RYMainWindow::ready()
{
    FNENTER();
    FNEMIT(readied);
    FNRTNVOID();
    emit readied();
}

void RYMainWindow::clear(const Uid &aUid)
{
    FNENTER();
    FNARG(aUid, Uid);
    WEXPECTGT(row(aUid), 0);
    const Index cRow = row(aUid);
    if (cRow >= 0)
    {
        faceGrid()->clear(aUid);
        mRowUidList[cRow] = Uid();
        OldestIterator tOldIt = mOldestUidMap.begin();
        do
        {
            if (tOldIt.value() == aUid)
            {
                mOldestUidMap.remove(tOldIt.key());
                break;
            }
            tOldIt++;
        }
        while (tOldIt != mOldestUidMap.end());
    }
    FNRTNVOID();
}

void RYMainWindow::start(const Uid &aUid)
{
    FNENTER();
    FNARG(aUid, Uid);
    WEXPECTNOT(contains(aUid));
    if (contains(aUid))     clear(aUid);
    Index tRow = makeAvailableRow(aUid);
    WEXPECTGE(tRow, 0);
    WEXPECTLT(tRow, Index(rows()));
    if (tRow >= 0 && tRow < Index(rows()))
        faceGrid()->set(aUid, mRowTripIxList[tRow]);
    FNRTNVOID();
}

void RYMainWindow::took(const Image &aImage)
{
    FNENTER();
    FNARG(aImage.size(), QSize);
<<<<<<< HEAD
<<<<<<< HEAD
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    #ifndef __clang_analyzer__
    FaceWidget * pFW = new FaceWidget(aImage, faceGrid());
    #endif
    ASSERT(!"done"); Q_UNUSED(pFW);

<<<<<<< HEAD
=======
    FaceWidget * pFW = new FaceWidget(aImage, this);
    ASSERT(!"finished"); Q_UNUSED(aImage);
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    FNRTNVOID();
}

void RYMainWindow::show(const Uid &aUid, FaceWidget *pFace)
{
    FNENTER();
    FNARG(aUid, Uid);
    WANTDO("FaceWidget string");
    WEXPECTIS(contains(aUid));
    if (contains(aUid))
    {
        const Index cRow = row(aUid);
        WEXPECTGE(cRow, 0);
        WEXPECTLT(cRow, mRowUidList.count());
        WEXPECTLT(cRow, mRowTripIxList.count());
        if (cRow >= 0
                && cRow < mRowUidList.count()
                && cRow < mRowTripIxList.count())
        {
            const Index cCol = mRowTripIxList[cRow].current();
            faceGrid()->set(Point(int(cRow), int(cCol)), pFace);
        }
    }
    FNRTNVOID();
}

bool RYMainWindow::contains(const Uid &aUid) const
{
    return mRowUidList.contains(aUid);
}

Index RYMainWindow::row(const Uid &aUid) const
{
    FNENTER();
    FNARG(aUid, Uid);
    Index result = -1;
    for (Index ix = 0; ix < mRowUidList.count(); ++ix)
        if (mRowUidList[ix] == aUid)
        {
            result = ix;
            break;
        }
    for (Index ix = result+1; ix < mRowUidList.count(); ++ix)
        WEXPECTNE(mRowUidList[ix], aUid);
    FNRTNVALUE(result, Index);
    return result;
}

Index RYMainWindow::makeAvailableRow(const Uid &aUid)
{
    FNENTER();
    FNARG(aUid, Uid);
    Index result = -1;
    if (mRowUidList.contains(Uid()))
    {
        for (Index row = 0; row < mRowUidList.count(); ++row)
            if (mRowUidList[row] == Uid())
            {
                result = row;
                break;
            }
    }
    else
    {
        OldestIterator tOldIt = mOldestUidMap.begin();
        const Uid cOldestUid = tOldIt.value();
        result = row(cOldestUid);
        clear(cOldestUid);
        mOldestUidMap.remove(tOldIt.key());
    }
    ASSERT(result >=0 && result < mRowUidList.count());
    mRowUidList[result] = aUid;
    mRowTripIxList[result] = TripIx(faceGrid()->gridSize().cols());
    Milliseconds tEMS = MillisecondTime::current();
    while (mOldestUidMap.contains(tEMS))    tEMS++;
    mOldestUidMap.insert(tEMS + 1, aUid);
    FNRTNVALUE(result, Index);
    return result;
}
