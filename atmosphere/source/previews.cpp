// Small native previews. The host never needs an extra Qt image format plugin.
#include "image.h"
#include <QElapsedTimer>
#include <QFileInfo>
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  QString root = argv[1], dir = root + "/delivery/";
  QDir().mkpath(dir + "preview");
  auto preview = [&](QImage image, QString name) {
    if (!image.scaledToWidth(1024, Qt::SmoothTransformation)
             .save(dir + "preview/" + name + ".jpg", "JPEG", 92))
      qFatal("Cannot save preview");
  };
  for (QString slug : {"inlet", "ebb"})
    preview(read(root + "/masters/" + slug + ".webp"), slug);
  for (QString series : {"inlet", "crystal", "pass"})
    for (QString phase : {"dawn", "midday", "golden", "twilight", "midnight"}) {
      QString base = series + "-" + phase, path = dir + base + (series == "pass" ? ".jpg" : ".webp");
      QElapsedTimer timer;
      timer.start();
      auto img = read(path);
      auto ms = timer.elapsed();
      if (img.size() != QSize(3840, 2160))
        qFatal("Unexpected size");
      auto original = read(root + (series == "inlet"     ? "/uhd/" + base + ".png"
                                   : series == "crystal" ? "/plates/boreal-" + phase + ".png"
                                                         : "/plates/" + base + ".jpg"));
      if (series != "inlet" && img != original)
        qFatal("Unexpected colour change");
      double error = 0;
      for (int y = 0; y < 2160; y++) {
        auto a = (const QRgb *)img.constScanLine(y), b = (const QRgb *)original.constScanLine(y);
        for (int x = 0; x < 3840; x++) {
          int delta = qGray(a[x]) - qGray(b[x]);
          error += delta * delta;
        }
      }
      cout << base.toStdString() << " " << QFileInfo(path).size() << " " << ms << " "
           << sqrt(error / (3840 * 2160)) << endl;
      preview(img, base);
    }
}
