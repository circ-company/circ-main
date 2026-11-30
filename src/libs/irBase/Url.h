#pragma once

#include <QObject>

#include <QDir>
#include <QFileInfo>
#include <QList>
#include <QUrl>
#include <QUrlQuery>

#include <AText.h>
#include <ATextList.h>
#include <CText.h>
#include <CTextList.h>
#include <Types.h>
#include <Utility.h>


class Url
{
public: // types
    typedef QList<Url> List;

    enum Scheme : BYTE
    {
        $null = 0,
        $File,              //  1-Begin File
        File,               //  2
        Files,              //  3
        TextFile,           //  4
        $Dir,               //  5-Begin Dir
        Dir,                //  6
        WatchDir,           //  7
        $SQL,               //  8-Begin SQL
        SQL,                //  9
        SQLite,             // 10
        PgSQL,              // 11
        $Live,              // 12-Begin Live
        HttpCam,            // 13
        $max                // 14
    };

public: // ctors
    Url(const QString &aUrlStr, QUrl::ParsingMode mode=QUrl::TolerantMode);
    Url(const QString &aUrlStr, const Scheme aScheme);
    Url(const QDir &aDir);
    Url &operator =(const QString &aUrlStr);

public: // const
    bool isNull() const;
    bool isValid() const;
    bool isLocalFile() const;
    bool isLocalDir() const;
    AText string() const;
    CText schemeText() const;
    AText username() const;
    AText password() const;
    AText userinfo() const;
    AText host() const;
    WORD port() const;
    AText authority() const;
    AText path() const;
    AText path(const Index ix) const;
    Count pathCount() const;
    CTextList paths() const;
    QString toString(const bool encoded=false) const;
    QDir pathDir() const;
    QString localFllePath() const;
    QFileInfo localFlleInfo() const;
    QDir localDir() const;
    bool contains(const AText &queryName) const;
    AText value(const AText &queryName) const;
    AText operator [] (const AText &queryName) const;
    ATextList queryMapList();
    bool isNullScheme() const;
    bool isFileType() const;
    bool isDirType() const;
    bool isSqlType() const;
    bool liveType() const;
    bool inRangeScheme(const Scheme &lo, const Scheme &hi) const;
    Scheme scheme() const;
    BYTE schemeValue() const;
    CText schemeName() const;
    operator QVariant() const;
    bool less(const Url &other);
    bool operator < (const Url &other);

public: // non-const
    void clear();
    void set(const Scheme other);
    void set(const QString &s, QUrl::ParsingMode mode=QUrl::TolerantMode);
    void dir(const QDir &dir);
    bool type(const CText &sch);
    void nullifyScheme();
    bool scheme(const BYTE val);
    bool scheme(const CText &nam);

public: // static
    QStringList list(const QString delimtedUrls, const QChar hinge=QChar(';'));

private:
    Scheme mScheme=Scheme::$null;
    QUrl mUrl;
    QUrlQuery mQuery;
    AText mQueryText;
    ATextList mQueryList;
    ATextList::PairList mQueryPairs;
    ATextList::PairMMap mQueryPairMMap;
    QFileInfo mLocalFileInfo;
    QDir mLocalDir;
    AText mString;
    CText mSchemeText;
    AText mUsername;
    AText mPassword;
    AText mHost;
    WORD mPort;
    CText mPath;
    CTextList mPathList;

public: // QMetaType
    Url() = default;
    ~Url() = default;
    Url(const Url &) = default;
    const Url & it() const { return *this; }
};

extern bool operator < (const Url &lhs, const Url &rhs);

Q_DECLARE_METATYPE(Url);

inline AText Url::string() const { return mString; }
inline CText Url::schemeText() const { return mSchemeText; }
inline AText Url::operator [](const AText &queryName) const { return value(queryName); }
inline bool Url::isNullScheme() const { return Scheme::$null == mScheme; }
inline bool Url::isFileType() const { return inRangeScheme(Scheme::$File, Scheme::$Dir); }
inline bool Url::isDirType() const { return inRangeScheme(Scheme::$Dir, Scheme::$SQL); }
inline bool Url::isSqlType() const { return inRangeScheme(Scheme::$SQL, Scheme::$Live); }
inline bool Url::liveType() const { return inRangeScheme(Scheme::$Live, Scheme::$max); }
inline AText Url::username() const  { return mUsername; }
inline AText Url::password() const  { return mPassword; }
inline AText Url::path() const  { return mPath; }
inline Count Url::pathCount() const  { return mPathList.count(); }
inline CTextList Url::paths() const { return mPathList; }
inline QString Url::localFllePath() const { return localFlleInfo().filePath(); }
inline QFileInfo Url::localFlleInfo() const  { return mLocalFileInfo; }
inline Url::Scheme Url::scheme() const { return mScheme; }
inline BYTE Url::schemeValue() const { return BYTE(mScheme); }
inline bool Url::operator <(const Url &other) { return less(other); }
inline void Url::nullifyScheme() { mScheme = Scheme::$null; }
inline bool Url::scheme(const BYTE val) { mScheme = Scheme(val); return isValid(); }
inline void Url::set(const Scheme other) { mScheme = other; }

