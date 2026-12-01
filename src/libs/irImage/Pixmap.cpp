#include "Pixmap.h"


Pixmap::Pixmap(const QImage &aQImage)
    : QPixmap(QPixmap::fromImage(aQImage)) {;}
