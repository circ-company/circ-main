#pragma once


#include "DataProperty.h"
#include <QSharedData>

#include <QList>
#include <QString>
#include <QVariant>

#include <AText.h>
#include <Key.h>
#include <Types.h>
#include <Uid.h>
#include <UidList.h>
#include <KeyMap.h>

#define IDENT_DATAPROPS(TND) \
    TND(Uid, uid, 0) \
    TND(IdNo, idno, 0) \
    TND(Key, key, Key()) \
    TND(AText, name, AText()) \
    TND(KeyMap, var, KeyMap()) \
    TND(Uid, parentuid, Uid()) \
    TND(UidList, childuids, UidList()) \
    TND(Milliseconds, ctorEms, 0) \
    TND(QWORD, ctorSeq, 0) \

class IdData : public QSharedData
{
    DECLARE_CHILD_DATAPROPS(IDENT_DATAPROPS);
public:
    IdData(void)
    {
        DEFINE_DATAPROPS_CTORS(IDENT_DATAPROPS);
    }
};

class Id
{
    DECLARE_PARENT_DATAPROPS(IDENT_DATAPROPS);
    DECLARE_DATAPROPS(Id, IdData);

public: // types
    typedef QList<Id> List;

public: // our ctors
    Id(const bool nilUid); // else maxUid
    Id(const Uid &u);
    Id(const Uid &u, const IdNo i);
    Id(const Uid &u, const Key &k);
    Id(const Uid &u, const AText &aName);
    Id(const IdNo i);
    Id(const Key &k);
    Id(const AText &aName);
    Id(const Uid &u, const IdNo i, const Key &k, const AText &aName);

public: // const
    bool isNull() const;
    bool isNil() const;
    bool isValid() const;
    bool less(const Id &rhs) const;
    bool operator < (const Id &rhs) const;
    QString toString() const;
    QVariant toVariant() const;

public: // non-const
    void clear();
    void uid(const bool nilUid); // else maxUid
    void set(const Uid::Version ver);
    void set(const Uid &u, const IdNo i);
    void set(const Uid &u, const Key &k);
    void set(const Uid &u, const AText &aName);
    void set(const Uid &u, const IdNo i, const Key &k, const AText &aName);

private:
    static QWORD smCtorSeq;
};

extern bool operator < (const Id &lhs,const Id &rhs);
extern QDebug operator << (QDebug debug, const Id &ident);

inline bool Id::isNull() const { return uid().isNull(); }
inline bool Id::isNil() const { return uid().isNil(); }
inline bool Id::isValid() const { return ! isNil(); }
inline bool Id::operator <(const Id &rhs) const { return less(rhs); }
inline void Id::uid(const bool nilUid) { uid(Uid(nilUid)); }





