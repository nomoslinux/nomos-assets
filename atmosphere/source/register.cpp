#include "image.h"
int main(int argc, char **argv) {
  bool high = argc == 3 && QString(argv[2]) == "uhd";
  if (argc != 2 && !high)
    return 2;
  QString dir = argv[1];
  int misses = 0;
  cout << "family sample x y dx dy normalizedGradientCorrelation" << endl;
  for (bool north : {false, true}) {
    auto a = read(dir + (north  ? "/masters/Boreal-Dawn.png"
                         : high ? "/masters/inlet-uhd.png"
                                : "/masters/inlet.webp"));
    for (QString key : {"reference", "dawn", "midday", "golden", "twilight", "midnight"}) {
      bool pair = key == "reference";
      auto b = pair ? read(dir + (north  ? "/masters/Boreal.png"
                                  : high ? "/masters/ebb-uhd.png"
                                         : "/masters/ebb.webp"))
                    : read(dir + (high && !north ? "/uhd/" : "/plates/") +
                           (north ? "boreal" : "inlet") + "-" + key + ".png");
      int crop = (north || pair) ? 0 : high ? 120 : 60;
      if (a.width() != b.width() || a.height() - crop * 2 != b.height())
        return 2;
      if ((north && key == "dawn") || (!north && key == "golden")) {
        if (b != a.copy(0, crop, b.width(), b.height()))
          qFatal("Reference anchor mismatch");
      }
      QVector<QPoint> pts =
          north ? QVector<QPoint>{{150, 434}, {214, 431}, {402, 436}, {489, 469}, {600, 438},
                                  {779, 431}, {882, 435}, {343, 203}, {523, 312}, {624, 361},
                                  {736, 212}, {318, 281}, {474, 453}}
                : QVector<QPoint>{{78, 370},  {470, 428}, {735, 515}, {565, 480}, {878, 310},
                                  {430, 348}, {860, 185}, {857, 400}, {250, 488}};
      auto c = [](QImage &ib, int x, int y) { return qGray(((const QRgb *)ib.constScanLine(y))[x]); };
      auto e = [&](QImage &ib, int x, int y) {
        return array<double, 2>{double(c(ib, x + 2, y) - c(ib, x - 2, y)),
                                double(c(ib, x, y + 2) - c(ib, x, y - 2))};
      };
      for (auto pt : pts) {
        pt *= (north || high) ? 4 : 2;
        double best = -2;
        int bx = 0, by = 0;
        int r = north ? 40 : 32;
        for (int dy = pair ? -22 : -6; dy <= (pair ? 14 : 6); dy++)
          for (int dx = pair ? -44 : -6; dx <= (pair ? 15 : 6); dx++) {
            double aa = 0, bb = 0, ab = 0;
            for (int y = pt.y() - r; y < pt.y() + r; y += 3)
              for (int x = pt.x() - r; x < pt.x() + r; x += 3) {
                auto v = e(a, x, y), w = e(b, x + dx, y + dy - crop);
                for (int i : {0, 1}) {
                  aa += v[i] * v[i];
                  bb += w[i] * w[i];
                  ab += v[i] * w[i];
                }
              }
            double corr = ab / sqrt(aa * bb + 1);
            if (corr > best) {
              best = corr;
              bx = dx;
              by = dy;
            }
          }
        cout << (north ? "boreal" : "inlet") << " " << key.toStdString() << " " << pt.x() << " "
             << pt.y() << " " << bx << " " << by << " " << setprecision(3) << best << endl;
        if (!pair && (bx || by || best < .4))
          misses++;
      }
    }
  }
  return misses ? 1 : 0;
}
