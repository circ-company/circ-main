#pragma once

#include "ryBaseInput.h"
#include <QObject>

#include <FileInfoList.h>

class ryFilesInput : public ryBaseInput
{
    Q_OBJECT
public: // types

public: // ctors
    ryFilesInput(const QDir &aDir, QObject *parent=nullptr);

public slots:
    virtual void initialize() override;
    virtual void setup() override;
    virtual void start() override;

signals:

public: // const

public: // non-const

private:
    FileInfoList mFIList;
};

