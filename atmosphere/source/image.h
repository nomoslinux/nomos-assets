#include <QDir>
#include <QFile>
#include <QImage>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <webp/decode.h>
using namespace std;
QImage read(QString f) {
  if (f.endsWith("webp")) {
    QFile q(f);
    if (!q.open(QIODevice::ReadOnly))
      qFatal("missing webp");
    auto bytes = q.readAll();
    int w, h;
    auto px = WebPDecodeRGBA((uint8_t *)bytes.constData(), bytes.size(), &w, &h);
    QImage t = QImage(px, w, h, w * 4, QImage::Format_RGBA8888).convertToFormat(QImage::Format_RGB32);
    WebPFree(px);
    return t;
  }
  QImage im(f);
  if (im.isNull())
    qFatal("missing file");
  return im.convertToFormat(QImage::Format_RGB32);
}
