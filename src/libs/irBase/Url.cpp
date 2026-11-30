#include "Url.h"

#include <QtDebug>
#include <QDir>
#include <QVariant>

Url::Url(const QString &aUrlStr, QUrl::ParsingMode mode)
    : mScheme(Scheme::$null) { set(aUrlStr, mode); }
Url::Url(const QString &aUrlStr, const Scheme aScheme)
    : mScheme(aScheme) { set(aUrlStr); }
Url::Url(const QDir &aDir) : mScheme(Dir) { set(aDir.path()); }

Url &Url::operator =(const QString &aUrlStr)
{
    set(aUrlStr);
    return *this;
}

bool Url::isNull() const
{
    return mUrl.isEmpty() || isNullScheme();
}

bool Url::isValid() const
{
    return mUrl.isValid() && ! isNullScheme();
}

bool Url::isLocalFile() const
{
  //  qInfo() << Q_FUNC_INFO << mUrl.toString() << mUrl.isLocalFile() << mUrl.toLocalFile();
    bool result = false;
    QUrl tQUrl(mUrl);
    if (isFileType()) tQUrl.setScheme(schemeName());
    if (tQUrl.isLocalFile())
    {
        const QString cFileString =  tQUrl.toLocalFile();
        QFileInfo tFI(cFileString);
        result |= tFI.isFile() && tFI.exists();
    }
//    qInfo() << Q_FUNC_INFO << result << tQUrl << tQUrl.isLocalFile() << tQUrl.toLocalFile();
    return result;
}

bool Url::isLocalDir() const
{
    bool result = false;
//    qInfo() << Q_FUNC_INFO << mUrl.toString() << mUrl.isLocalFile() << mUrl.toLocalFile();
    if (isLocalFile())
    {
        const QString cFileString =  localFlleInfo().path();
        QFileInfo tFI(cFileString);
        if (tFI.isDir())
        {
            QDir tDir(cFileString);
            result |= tDir.isReadable();
        }
    }
    return result;
}

AText Url::authority() const
{
    return username() + AText(":") + password();
}

QString Url::toString(const bool encoded) const
{
    QUrl tUrl = mUrl;
    tUrl.setQuery(mQuery);
    return encoded ? tUrl.toEncoded() : tUrl.toString();
}

QDir Url::pathDir() const
{
    return QDir(mUrl.path());
}

QDir Url::localDir() const
{
    QDir result;
    if (isLocalFile())
    {
        const QString cFileString =  mUrl.toLocalFile();
        QFileInfo tFI(cFileString);
        if (tFI.isDir())
            result = QDir(cFileString);
    }
    return result;
}

bool Url::contains(const AText &queryName) const
{
    return mQueryPairMMap.contains(queryName);
}

AText Url::value(const AText &queryName) const
{
    return mQueryPairMMap.value(queryName);
}

ATextList Url::queryMapList()
{
    return ATextList::toList(mQueryPairMMap);
}

void Url::clear()
{
    nullifyScheme(), mUrl.clear(), mQuery.clear(), mQueryText.clear(),
        mQueryList.clear(), mQueryPairs.clear(), mQueryPairMMap.clear();
}

void Url::set(const QString &s, QUrl::ParsingMode mode)
{
//    qInfo() << Q_FUNC_INFO << s << mode;
    clear();
    mUrl.setUrl(s, mode);
    mQuery.setQuery(mUrl.query());
    mUrl.setQuery("");

    mQueryText = mQuery.toString();
    if ( ! mQueryText.isEmpty())
    {
        mQueryList = mQueryText.split('&');
        mQueryPairs = mQueryList.ATextList::splitPairs('=');
        foreach (const AText::Pair cPair,  mQueryPairs)
        {
            const AText cName = cPair.first;
            const AText cValue = cPair.second;
            mQueryPairMMap.insert(cName, cValue);
        }
    }

    mString = s;
    mSchemeText = mUrl.scheme();
    set(scheme());
    if (isFileType())
    {
        mUrl.setScheme(mSchemeText = "file");
        mLocalFileInfo = QFileInfo(mUrl.toLocalFile());
//        qDebug() << mUrl << mScheme << mLocalFileInfo;
    }
    mUsername = mUrl.userName();
    mPassword = mUrl.password();
    mHost = mUrl.host();
    mPort = mUrl.port();
    mPath = mUrl.path();
    mPathList = mPath.split(QDir::separator().cell());
//    qDebug() << Q_FUNC_INFO << string() << scheme() << nameType()
  //          << authority() << path() << pathCount() << pathDir()
    //        << localFlleInfo() << localDir() << queryMapList();
}

void Url::dir(const QDir &dir)
{
    mUrl.setPath(dir.path());
}

bool Url::type(const CText &sch)
{
    bool result = ! sch.isEmpty();
    if (result) result &= scheme(sch);
    if (result) mUrl.setScheme(schemeName());
    return result;
}

bool Url::inRangeScheme(const Scheme &lo, const Scheme &hi) const
{
    return Utility::inRange(lo, mScheme, hi);
}

CText Url::schemeName() const
{
    return QVariant(mScheme).toString();
}

Url::operator QVariant() const
{
    QVariant result;
    QUrl tQUrl = mUrl;
    tQUrl.setQuery(mQuery);
    result.setValue(tQUrl);
    return result;
}

bool Url::less(const Url &other)
{
    return toString() < other.toString();
}

bool Url::scheme(const CText &nam)
{
    mScheme = Scheme(Utility::fromName($null, nam, $max));
    return inRangeScheme($null, $max);
}

QStringList Url::list(const QString delimtedUrls, const QChar hinge)
{
    QStringList result;
    foreach (QString s, delimtedUrls.split(hinge))
    {
        Url tUrl(s);
        if (tUrl.isValid())
            result << s;
    }
    return result;
}

bool operator < (const Url &lhs, const Url &rhs)
{
    return lhs.string() < rhs.string();
}


