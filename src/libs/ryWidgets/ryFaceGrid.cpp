#include "ryFaceGrid.h"

#include <QColor>
#include <QGridLayout>
#include <QList>
#include <QPainter>
#include <QPainterPath>
#include <QString>

#include <Log.h>
#include <Point.h>
#include <SCRect.h>
#include <Size.h>
#include <Types.h>

#include "FaceWidget.h"

ryFaceGrid::ryFaceGrid(QWidget *parent)
    : QWidget(parent)
{
    FNENTER();
    setObjectName("ryFaceGrid");
    FNRTNVOID();
}

void ryFaceGrid::initialize()
{
    FNENTER();
    mpLayout = new QGridLayout;
    layout()->setObjectName("ryFaceGrid::layout");
    FNRTNVOID();
}

void ryFaceGrid::setup()
{
    FNENTER();
    const Count cGridCount = gridSize().area();
    for (Index ix = 0; ix < Index(cGridCount); ++ix)
    {
        FaceWidget * pDummyFace = new FaceWidget(parentWidget());
        pDummyFace->dummy(ix);
        set(ix, pDummyFace);
    }
    setLayout(layout());
    FNRTNVOID();
}

Point ryFaceGrid::gridPoint(const Index aGridIx) const
{
    return Point(gridSize(), aGridIx);
}

bool ryFaceGrid::contains(const Uid aUid) const
{
    FNENTER();
    FNARG(aUid, Uid);
    bool result = false;
    if (mUidTripIxMap.contains(aUid))
        result = true;
    FNRTNVALUE(result, bool);
    return result;
}

ryFaceGrid::TripIx ryFaceGrid::tripix(const Uid aUid) const
{
    FNENTER();
    FNARG(aUid, Uid);
    ryFaceGrid::TripIx result;
    if (contains(aUid))
        result = mUidTripIxMap[aUid];
    FNRTNVALUE(result.toString(), QString);
    return result;
}

void ryFaceGrid::clear(const Uid aUid)
{
    FNENTER();
    FNARG(aUid, Uid);
    if (contains(aUid))
    {
        TripIx tix = mUidTripIxMap[aUid];
        for (Index gix = tix.lower(); gix <= tix.upper(); ++gix)
        {
            const Point cPt = gridPoint(gix);
            QLayoutItem * pLI = mpLayout->
                    itemAtPosition(cPt.row(), cPt.col());
            CKPOINTER(pLI);
            FaceWidget * pFW = qobject_cast<FaceWidget *>(pLI->widget());
            WCKPOINTER(pFW);
            if (pFW && pFW->notDummy())
            {
                FaceWidget * pDummy = new FaceWidget(this);
                pDummy->dummy(gix);
                set(gix, pDummy);
            }

        }
        mUidTripIxMap.remove(aUid);
    }
    FNRTNVOID();
}

void ryFaceGrid::set(const Uid aUid, const TripIx tix)
{
    FNENTER();
    FNARG(aUid, Uid);
    FNARG(tix.toString(), QString);
    WEXPECTNOT(mUidTripIxMap.contains(aUid));
    WEXPECTNOT(tix.isEmpty());
    mUidTripIxMap.insert(aUid, tix);
    FNRTNVOID();
}

void ryFaceGrid::set(const Uid aUid, FaceWidget *pFace)
{
    FNENTER();
    FNARG(aUid, Uid);
    FNARG(pFace->size(), QSize);
    WEXPECTIS(mUidTripIxMap.contains(aUid));
    if (mUidTripIxMap.contains(aUid))
    {
        Triple<Index> tTriple = mUidTripIxMap[aUid];
        Index ix = tTriple.increment();
        set(ix, pFace);
    }
    FNRTNVOID();
}

void ryFaceGrid::set(const Index aGridIx, FaceWidget *pFace)
{
    FNENTER();
    FNARG(aGridIx, Index);
    FNARG(pFace->size(), QSize);
    const Point cPoint = gridSize().position(aGridIx);
    set(cPoint, pFace);
    FNRTNVOID();
}

void ryFaceGrid::set(const Point aGridPt, FaceWidget *pFace)
{
    FNENTER();
    FNARG(aGridPt(), QPoint);
    FNARG(pFace->size(), QSize);
    layout()->addWidget(pFace, aGridPt.row(), aGridPt.col());
    FNRTNVOID();
}
