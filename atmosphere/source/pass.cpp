// Offline print plates, in a 1920 x 1080 drawing space. No application code.
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPainter>
#include <QPainterPath>
#include <cmath>
#include <random>
using C = QColor;
using P = QPointF;
using Path = QPainterPath;
std::mt19937 rng;
double r(double a = 0, double b = 1) { return a + (b - a) * double(rng()) / rng.max(); }
double sq(double x) { return x * x; }
C ink(C c, double a) {
  c.setAlphaF(std::clamp(a, 0., 1.));
  return c;
}
C mix(C a, C b, double f) {
  f = std::clamp(f, 0., 1.);
  return C::fromRgbF(a.redF() * (1 - f) + b.redF() * f, a.greenF() * (1 - f) + b.greenF() * f,
                     a.blueF() * (1 - f) + b.blueF() * f);
}
QLinearGradient grad(P a, P b, C x, C y) {
  QLinearGradient g(a, b);
  g.setColorAt(0, x);
  g.setColorAt(1, y);
  return g;
}
QLinearGradient vert(double a, double b, C x, C y) { return grad({0, a}, {0, b}, x, y); }
QPainter p;
C sky, air, lamp, mist, hill, deep, lit, sea, clay;
int k;
void line(P a, P b, C c, double w = 1) {
  p.setPen(QPen(c, w, Qt::SolidLine, Qt::RoundCap));
  p.drawLine(a, b);
  p.setPen(Qt::NoPen);
}
void poly(QPolygonF v, QBrush br) {
  p.setBrush(br);
  p.drawPolygon(v);
}
void disk(P a, double radius, QBrush b) {
  p.setBrush(b);
  p.drawEllipse(a, radius, radius);
}
void bloom(P a, double radius, C c, double t) {
  QRadialGradient g(a, radius);
  for (double h : {0., .25, .5, .75, 1.})
    g.setColorAt(h, ink(c, t * sq(1 - h)));
  disk(a, radius, g);
}
void heavens(P sun, bool north) {
  auto g = vert(0, north ? 780 : 541, sky, air);
  g.setColorAt(.56, mix(sky, air, k == 4 ? .31 : .55));
  p.fillRect(0, 0, 1920, 1080, g);
  bloom(sun, north ? 910 : 710, lit, k == 4 ? .16 : .43);
  rng.seed(1523);
  if (k >= 3)
    for (int n = 0; n < (north ? 1050 : 350); n++) {
      double x = r(0, 1920), y = r(0, 640), d = r(.2, 1.2);
      disk({x, y}, d, ink(lit, r(.22, .88) * (1 - y / 650) * (k == 4 ? 1 : .46)));
    }
}
void water(double start, double x, double pathWidth) {
  auto base = vert(start, 1080, mix(sea, air, k == 4 ? .32 : .67), mix(sea, deep, .38));
  base.setColorAt(.43, sea);
  p.fillRect(QRectF(0, start, 1920, 1080 - start), base);
  p.save();
  p.translate(x, start);
  p.scale(pathWidth, 1);
  bloom({0, 0}, 680, lit, k == 4 ? .23 : .51);
  p.restore();
  rng.seed(7343);
  for (int i = 0; i < 6700; i++) {
    double h = r(), y = start + (1080 - start) * h, u = r(-40, 1920);
    double d = std::exp(-sq((u - x) / (pathWidth * (175 + 220 * h))));
    line({u, y}, {u + r(3, 48) * (h + .35), y},
         ink(r() < .48 + d * .28 ? lit : deep, r(.025, .17) + d * .18), r(.3, 1.4) * (h + .5));
  }
  for (int i = 0; i < 480; i++) {
    double h = sq(r()), y = start + h * (1080 - start),
           u = x + (r() - r()) * (130 + h * 200) * pathWidth;
    line({u, y}, {u + r(3, 40), y}, ink(lit, r(.2, .93) * (1 - .8 * h)), r(.65, 2.7));
  }
}
void veil() {
  QList<P> hem = {{-90, 180},  {203, 270},  {442, 124},  {738, 406}, {984, 291},
                  {1218, 461}, {1586, 196}, {1754, 260}, {2050, 85}};
  double strength = QList<double>{.29, .24, .25, .57, .95}[k];
  rng.seed(233);
  for (int i = 0; i < hem.size() - 1; i++) {
    P a = hem[i], b = hem[i + 1], c = a + P(70 + (a.x() - 820) * .3, -534),
      d = b + P(70 + (b.x() - 820) * .3, -534);
    C l = i % 2 ? lamp : clay;
    auto g = vert((a.y() + b.y()) * .5, -60, ink(l, strength * .64), ink(l, 0));
    poly({a, b, d, c}, g);
    poly({a, b, i % 2 ? c : d}, grad(a, b, ink(lit, 0), ink(lit, .36 * strength)));
    for (int n = 0; n < 255; n++) {
      double f = r();
      P u = a + (b - a) * f, v = c + (d - c) * f;
      QPen pen(grad(u, v, ink(l, r(.02, .25) * strength), ink(l, 0)), r(.2, 1.25));
      p.setPen(pen);
      p.drawLine(u, v);
      p.setPen(Qt::NoPen);
    }
  }
}
void boreal() {
  heavens(k == 0 ? P(420, 510) : P(1440, 557), true);
  bloom({1120, 424}, 730, lit, k == 4 ? .37 : .14);
  veil();
  bloom({1120, 464}, 520, lamp, k == 4 ? .36 : .12);
  rng.seed(612);
  for (int j = 0; j < 2; j++) {
    Path range;
    range.moveTo(0, 865);
    for (int i = 0; i <= 26; i++)
      range.lineTo(i * 80, 604 + 73 * j + r(-97, 47));
    range.lineTo(2080, 865);
    p.fillPath(range, vert(537, 821, mix(mist, hill, .42 * j), mix(air, mist, .31)));
  }
  auto peak = [](P a, P t, P b, C base, double cap) {
    double h = a.y() - t.y(), w = b.x() - a.x();
    double lean = r(-.086, .081);
    P m = t + P(w * (.052 + lean), h * r(.19, .38)), n = t + P(w * (-.063 + lean), h * r(.50, .73)),
      s = t + P(w * (.036 + lean), h);
    C face = mix(base, lamp, cap), dark = mix(base, deep, .54);
    C left = k == 2 ? dark : face, right = k == 2 ? face : dark;
    poly({a, t, b}, vert(t.y(), a.y(), base, deep));
    poly({a, t, m, n, s}, grad(t, a, left, base));
    poly({b, t, m, n, s}, grad(t, b, right, deep));
    P l = a + (t - a) * r(.41, .72), rp = b + (t - b) * r(.40, .69);
    poly({t, l, m}, grad(t, m, mix(left, lit, .36 * cap), left));
    poly({t, rp, m}, grad(t, m, mix(right, lit, .45 * cap), right));
    poly({l, n, m}, ink(deep, .18));
    P fold = t + (m - t) * .46;
    poly({t, l, fold}, ink(lit, .14));
    poly({t, rp, fold}, ink(deep, .13));
    poly({l, n, l + (m - l) * .59}, ink(face, .29));
    poly({n, m, rp + (b - rp) * .18}, ink(deep, .21));
    poly({n, s, n + (rp - n) * .62}, ink(hill, .28));
    poly({a, n, l + (a - l) * .38}, ink(hill, .53));
    poly({n, rp, m}, ink(lit, .13));
    poly({l, a, n}, ink(deep, .20));
    poly({n, b, rp}, ink(deep, .34));
    poly({a, n, s}, ink(deep, .16));
    poly({n, rp, (rp + b) * .5}, ink(base, .44));
    for (int i = 1; i < 24; i++) {
      double f = i / 24.;
      line(t + (l - t) * f, t + (m - t) * f, ink(lit, .10), .64);
    }
  };
  // The near spurs frame a saddle. In the evening, the western faces go dark.
  double a = QList<double>{.88, .99, .94, .51, .27}[k];
  peak({-220, 863}, {54, 496}, {585, 863}, hill, .61 * a);
  peak({535, 863}, {901, 638}, {1261, 863}, hill, .54 * a);
  peak({1380, 863}, {1860, 505}, {2260, 863}, hill, .59 * a);
  peak({664, 863}, {1174, 563}, {1727, 863}, hill, .74 * a);
  peak({63, 863}, {401, 344}, {922, 863}, hill, a);
  peak({-185, 863}, {279, 484}, {693, 863}, mix(hill, deep, .26), a * .63);
  peak({853, 863}, {1561, 429}, {2060, 863}, mix(hill, deep, .12), a);
  peak({1090, 863}, {1331, 575}, {1736, 863}, mix(hill, deep, .32), a * .50);
  peak({1462, 863}, {1857, 521}, {2168, 863}, mix(hill, deep, .53), a * .43);
  peak({-250, 863}, {100, 601}, {642, 863}, mix(hill, deep, .58), a * .4);
  p.fillRect(0, 733, 1920, 130, vert(733, 863, ink(mist, 0), ink(mist, .48)));
  water(863, k == 0 ? 774 : 1100, 1.6);
  // Ice floes
  for (int i = 0; i < 85; i++) {
    double t = r(), x = r(-160, 1920), y = 870 + 215 * t, w = r(26, 286) * (t + .28);
    poly({{x, y}, {x + w, y}, {x + w * .32, y + w * r(.01, .095)}},
         ink(r() < .55 ? deep : lit, r(.06, .29)));
  }
  poly({{0, 784}, {372, 866}, {765, 911}, {422, 934}, {0, 946}}, deep);
  poly({{0, 784}, {372, 866}, {0, 891}}, mix(deep, hill, .28));
  poly({{1920, 812}, {1334, 899}, {1920, 947}}, deep);
  poly({{1920, 812}, {1694, 889}, {1334, 899}}, mix(hill, deep, .74));
  poly({{0, 1080}, {0, 950}, {880, 1080}}, deep);
  poly({{1920, 1080}, {1920, 967}, {1050, 1080}}, deep);
}
int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  QString dir = QString::fromLocal8Bit(argv[1]);
  QFile file(dir + "/masters/pass.json");
  if (!file.open(QIODevice::ReadOnly))
    return 1;
  auto doc = QJsonDocument::fromJson(file.readAll()).object();
  for (QString id : doc["families"].toObject().keys())
    for (k = 0; k < 5; k++) {
      QString key = doc["keys"].toArray()[k].toString();
      auto pal = doc["families"][id][key].toObject();
      auto read = [&](QString s) {
        auto c = C::fromString(pal[s].toString());
        if (!c.isValid())
          qFatal("Invalid ink");
        return c;
      };
      sky = read("zenith");
      air = read("horizon");
      lamp = read("light");
      mist = read("haze");
      hill = read("ridge");
      deep = read("depth");
      lit = read("reflection");
      sea = read("water");
      clay = read("prism");
      QImage img(3840, 2160, QImage::Format_RGB32);
      p.begin(&img);
      p.scale(2, 2);
      p.setRenderHint(QPainter::Antialiasing);
      p.setPen(Qt::NoPen);
      boreal();
      p.end();
      // Stationary paper tooth at two scales.
      rng.seed(55);
      for (int y = 0; y < img.height(); y++) {
        auto row = reinterpret_cast<QRgb *>(img.scanLine(y));
        double grain = r(-1, 1);
        for (int x = 0; x < img.width(); x++) {
          QRgb q = row[x];
          int v = (r() - r()) * (k == 4 ? 5 : 11) + grain;
          auto tint = [v](int i) { return std::clamp(i + v, 0, 255); };
          row[x] = qRgb(tint(qRed(q)), tint(qGreen(q)), tint(qBlue(q)));
        }
      }
      if (!img.save(dir + "/plates/pass-" + key + ".jpg", "JPEG", 91))
        return 1;
    }
}
