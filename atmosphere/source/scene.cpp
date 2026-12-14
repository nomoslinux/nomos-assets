// Offline renderer. A single coordinate system supplies all permanent edges.
#include "image.h"
#include <QBuffer>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPainter>
#include <QPolygonF>
#include <cstdio>
#include <vector>

struct V {
  float r = 0, g = 0, b = 0;
  V operator+(V a) const { return {r + a.r, g + a.g, b + a.b}; }
  V operator-(V a) const { return {r - a.r, g - a.g, b - a.b}; }
  V operator*(float s) const { return {r * s, g * s, b * s}; }
  V operator*(V a) const { return {r * a.r, g * a.g, b * a.b}; }
  float luma() const { return .25f * r + .625f * g + .125f * b; }
  QRgb rgb() const {
    return qRgb(clamp(int(r + .5f), 0, 255), clamp(int(g + .5f), 0, 255),
                clamp(int(b + .5f), 0, 255));
  }
};
V mono(float a) { return {a, a, a}; }
V rgb(QRgb c) { return {float(qRed(c)), float(qGreen(c)), float(qBlue(c))}; }
V col(QJsonValue s) { return rgb(QColor::fromString(s.toString()).rgb()); }
V vec(QJsonValue a) {
  return {float(a[0].toDouble()), float(a[1].toDouble()), float(a[2].toDouble())};
}
float sat(float v) { return clamp(v, 0.f, 1.f); }
float sq(float v) { return v * v; }
float bell(float x, float y) { return expf(-x * x - y * y); }
float smooth(float v) {
  v = sat(v);
  return v * v * (3.f - 2.f * v);
}
template <class T> T mix(T a, T b, float t) { return a + (b - a) * t; }
QRgb px(const QImage &im, int x, int y) { return ((const QRgb *)im.constScanLine(y))[x]; }
struct Key {
  QString name;
  V top, rim, disc, scale, lift, ice, core, shadow, bounce;
  float pig, sunlit, glow, glint, cool, dawn, aurora, facets, sx, sy;
  explicit Key(QJsonObject o)
      : name(o["id"].toString()), top(col(o["top"])), rim(col(o["rim"])), disc(col(o["disc"])),
        scale(vec(o["scale"])), lift(vec(o["lift"])), ice(col(o["ice"])), core(vec(o["core"])),
        shadow(vec(o["shadow"])), bounce(vec(o["bounce"])) {
    pig = o["pigment"].toDouble();
    sunlit = o["sunlit"].toDouble();
    glow = o["glow"].toDouble();
    glint = o["glint"].toDouble();
    cool = o["cool"].toDouble();
    dawn = o["dawn"].toDouble();
    aurora = o["aurora"].toDouble();
    facets = o["facets"].toDouble();
    sx = o["sun"][0].toDouble();
    sy = o["sun"][1].toDouble();
  }
};
// Only broad, sky-only illumination may pass from the second Boreal print.
// Integrate out its edges before evaluating any frame. No donor coordinate transform.
struct Field {
  int w, h;
  vector<V> data;
  Field(const QImage &im, const QImage &mask, int W, int H) : w(W), h(H), data(w * h) {
    vector<int> n(w * h);
    for (int y = 0; y < im.height(); y++)
      for (int x = 0; x < im.width(); x++) {
        if (qRed(px(mask, x, y)) < 254)
          continue;
        V v = rgb(px(im, x, y));
        if (y > 1650 && v.luma() < 28)
          continue;
        int i = (y * h / im.height()) * w + x * w / im.width();
        data[i] = data[i] + v;
        n[i]++;
      }
    for (int i = 0; i < w * h; i++)
      data[i] = n[i] ? data[i] * (1.f / n[i]) : (i >= w ? data[i - w] : V{});
    for (int d : {1, w, 1, w}) {
      auto old = data;
      for (int i = 0; i < w * h; i++) {
        int x = d == 1 ? i % w : i / w;
        data[i] =
            (old[i - (x > 0 ? d : 0)] + old[i] * 2 + old[i + (x + 1 < (d == 1 ? w : h) ? d : 0)]) *
            .25f;
      }
    }
  }
  V at(float u, float v) const {
    float x = clamp(u * w - .5f, 0.f, w - 1.0001f), y = clamp(v * h - .5f, 0.f, h - 1.0001f);
    int i = int(y) * w + int(x);
    x -= int(x);
    y -= int(y);
    return mix(mix(data[i], data[i + 1], x), mix(data[i + w], data[i + w + 1], x), y);
  }
};
// RGB matte. Red = clear sky, green = water, blue = permanent ground.
QImage masks(const QImage &a, bool north, QJsonObject o) {
  QImage m(a.size(), QImage::Format_RGB32);
  m.fill(Qt::blue);
  for (int x = 0; x < a.width(); x++) {
    int y = north ? 1600 : 340;
    for (; y < (north ? 1970 : 568); y++) {
      V v = rgb(px(a, x, y));
      if (north) {
        if (v.luma() < 125)
          break;
      } else {
        int hits = 0;
        for (int j = 0; j < 6; j++) {
          auto c = rgb(px(a, x, y + j));
          if (c.r < 218 || c.r - c.b < 25)
            ++hits;
        }
        if (hits == 6)
          break;
      }
    }
    for (int j = 0; j < y; j++)
      ((QRgb *)m.scanLine(j))[x] = qRgb(255, 0, 0);
    if (north) {
      // Recover the original subpixel edge coverage so that the dawn fringe
      // cannot be amplified when the night sky turns dark.
      for (int j = y - 4; j < y + 4; j++) {
        float upper = qGray(px(a, x, j - 6)), lower = qGray(px(a, x, j + 6));
        int r = int(255 * sat((qGray(px(a, x, j)) - lower) / max(1.f, upper - lower)) + .5f);
        ((QRgb *)m.scanLine(j))[x] = qRgb(r, 0, 255 - r);
      }
    }
  }
  if (!north) {
    QPolygonF p;
    auto pts = o["waterline"].toArray();
    for (auto pt : pts)
      p << QPointF(pt[1].toDouble(), pt[0].toDouble());
    for (int i = pts.size() - 1; i >= 0; i--)
      p << QPointF(pts[i][2].toDouble(), pts[i][0].toDouble());
    QPainter painter(&m);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(Qt::green);
    painter.setPen(Qt::NoPen);
    painter.drawPolygon(p);
    painter.end();
    // Feather only the lighting mask. Its edge cannot draw a second shoreline.
    for (int pass = 0; pass < 2; pass++) {
      QImage src = m.copy();
      for (int y = 577; y < 1193; y++)
        for (int x = 6; x < 1914; x++) {
          int sum = 0;
          for (int i = -6; i <= 6; i++)
            sum += qGreen(px(src, x + (pass ? 0 : i), y + (pass ? i : 0)));
          int g = sum / 13;
          ((QRgb *)m.scanLine(y))[x] = qRgb(0, g, 255 - g);
        }
    }
  }
  return m;
}
struct Sky {
  float x, y, radius, amount, glint, glow;
  V hue;
};
struct Scene {
  QString root, id;
  bool north;
  QImage master, other, mask, skyPlate;
  QJsonObject o;
  vector<Key> keys;
  int W, H, crop;
  float sunRadius, moonRadius, width;
  Scene(QString dir, QString family, bool create) : root(dir), id(family), north(family == "boreal") {
    QString d = root + "/masters/";
    QFile f(d + id + ".json");
    if (!f.open(QIODevice::ReadOnly))
      qFatal("No master");
    o = QJsonDocument::fromJson(f.readAll()).object();
    for (auto k : o["keys"].toArray())
      keys.emplace_back(k.toObject());
    const QStringList expected{"dawn", "midday", "golden", "twilight", "midnight"};
    if (keys.size() != 5)
      qFatal("Missing key");
    for (int i = 0; i < 5; i++)
      if (keys[i].name != expected[i])
        qFatal("Unexpected key order");
    master = read(d + o["geometry"].toString());
    other = read(d + o[north ? "illumination" : "pigment"].toString());
    W = master.width();
    H = master.height();
    crop = o["viewport"][1].toInt();
    if (master.size() != other.size() || W != o["sourceSize"][0].toInt() ||
        H != o["sourceSize"][1].toInt())
      qFatal("Reference dimensions have changed");
    if (master.size() != (north ? QSize(3840, 2160) : QSize(1920, 1200)) || crop != (north ? 0 : 60))
      qFatal("Unexpected source or viewport");
    if (north && (o["fieldWidth"].toInt() != 48 || o["fieldHeight"].toInt() != 27))
      qFatal("Keep the light field at 48 x 27");
    sunRadius = o["sunRadius"].toDouble();
    moonRadius = o["moonRadius"].toDouble();
    width = o["reflectionWidth"].toDouble();
    QString p = d + id + "-regions.png";
    if (create) {
      mask = masks(master, north, o);
      if (!mask.save(p))
        qFatal("Cannot save matte");
    } else
      mask = read(p);
    if (mask.size() != master.size())
      qFatal("Wrong mask size");
  }
  V boreal(int x, int y, const Key &k, const Field &daylight, const Field &night) const {
    V p = rgb(px(master, x, y));
    if (k.dawn == 1)
      return p;
    float u = (x + .5f) / W, v = (y + .5f) / H;
    float sky = qRed(px(mask, x, y)) / 255.f;
    bool rim =
        y > 1600 && y < 1970 && qRed(px(mask, x, y - 5)) > 245 && qRed(px(mask, x, y + 5)) < 10;
    V ground = (rim ? rgb(px(master, x, y + 6)) : p) * k.shadow + k.bounce;
    if (rim)
      p = rgb(px(master, x, y - 6));
    if (sky == 0)
      return ground;
    V low = daylight.at(u, v), light = night.at(u, v);
    V delta = p - low;
    float core = bell((u - k.core.r) / .232f, (v - k.core.g) / .39f) * k.core.b;
    V base = mix(k.top, k.rim, smooth(v / .91f));
    base = mix(base, light, k.aurora);
    base = mix(base, k.ice, core);
    // Refract colour through the same engraved planes, retaining the fine branch lines.
    V reflected = mix(delta, mono(delta.luma()), k.aurora * .96f + .029f);
    float rad = bell((u - .5f) / .27f, (v - .47f) / .49f);
    V prism = base + reflected * (k.facets * (1 - k.aurora * .18f));
    prism = prism + V{18, 14, -3} * ((1 - k.aurora) * rad * k.core.b);
    float star = smooth((delta.luma() - 60) / 36);
    V fixed = mix(prism, V{234, 244, 255}, star * (.25f + k.aurora * .6f));
    return mix(ground, mix(fixed, p, k.dawn), sky);
  }
  // Evaluate the local time on a closed curve. The disc goes behind the distant hills.
  Sky emitter(float t) const {
    int n = int(t) % 5, h = (n + 1) % 5;
    float s = t - int(t), f = smooth(s);
    auto a = keys[n], b = keys[h];
    auto hermite = [s](float a, float b, float u, float v) {
      return mix(a, b, smooth(s)) + s * (1 - s) * ((1 - s) * u - s * v);
    };
    float vx[] = {240, 445, 320, 0, 0}, vy[] = {-258, 0, 185, 0, 0};
    Sky z{hermite(a.sx, b.sx, vx[n], vx[h]),
          hermite(a.sy, b.sy, vy[n], vy[h]),
          sunRadius * (1 - .13f * (n == 0   ? f
                                   : n == 1 ? 1 - f
                                            : 0)),
          1,
          mix(a.glint, b.glint, f),
          mix(a.glow, b.glow, f),
          mix(a.disc, b.disc, f)};
    if (n == 3) {
      z.glow = b.glow * f;
      z.x = mix(360.f, b.sx, f);
      z.y = mix(706.f, b.sy, f);
      z.radius = moonRadius;
      z.hue = b.disc;
      z.amount = smooth(s * 2);
      z.glint = b.glint * f;
    }
    if (n == 4) {
      if (s < .5f) {
        z.x = mix(a.sx, 1370.f, smooth(2 * s));
        z.y = mix(a.sy, 704.f, smooth(s * 2));
        z.radius = moonRadius;
        z.hue = a.disc;
        z.amount = 1 - smooth(2 * s);
        z.glint = a.glint * z.amount;
      } else {
        z.x = mix(329.f, b.sx, smooth(s * 2 - 1)) - 120 * (2 * s - 1) * (2 * s - 1) * (2 - 2 * s);
        z.y = mix(710.f, b.sy, smooth(2 * s - 1)) + 129 * (2 * s - 1) * (2 * s - 1) * (2 - 2 * s);
        z.hue = b.disc;
        z.amount = smooth(s * 2 - 1);
        z.glint = b.glint * z.amount;
      }
    }
    return z;
  }
  struct Light {
    V top, rim, scale, lift;
    float pig, sunlit, cool, exact, evening;
    Sky z;
  };
  Light time(float t) const {
    int i = int(t) % 5;
    auto a = keys[i], b = keys[(i + 1) % 5];
    float f = smooth(t - int(t));
    return {mix(a.top, b.top, f),     mix(a.rim, b.rim, f),
            mix(a.scale, b.scale, f), mix(a.lift, b.lift, f),
            mix(a.pig, b.pig, f),     mix(a.sunlit, b.sunlit, f),
            mix(a.cool, b.cool, f),   mix(i == 2 ? 1.f : 0.f, i == 1 ? 1.f : 0.f, f),
            i == 3 ? (1 - f) : 0.f,   emitter(t)};
  }
  V inlet(int x, int y, Light k) const {
    // The ink separations are drawn afresh at the output resolution.
    // Light and the feathered water matte use the 1920-unit art coordinates.
    const bool high = !skyPlate.isNull();
    int sourceX = x, sourceY = y;
    V a = rgb(px(master, x, y)), b = rgb(px(other, x, y));
    auto z = k.z;
    if (high) {
      x /= 2;
      y /= 2;
    }
    auto m = px(mask, x, y);
    float sky = qRed(m) / 255.f, water = qGreen(m) / 255.f;
    if (high)
      sky = qRed(px(skyPlate, sourceX, sourceY)) / 255.f;
    if (sky > 0) {
      // Borrow clean paper tooth at the same elevation behind the extracted disc.
      bool old = sq(x + .5f - 1332) + sq(y + .5f - 404) < sq(138);
      V paper = old ? rgb(px(master, high ? abs(sourceX - 3320) : abs(x - 1660), sourceY)) : a;
      float h = sat(y / 541.f);
      V ink = mix(k.top, k.rim, h);
      V dust = paper - mix(V{229, 218, 201}, V{249, 227, 185}, h);
      V light = ink + dust * (1 - .63f * k.cool);
      float dx = (sourceX + .5f) / (high ? 2 : 1) - z.x, dy = (sourceY + .5f) / (high ? 2 : 1) - z.y;
      float halo = bell(dx / 520, dy / 392) * z.glow * z.amount;
      light = mix(light, z.hue, halo * .43f);
      if (k.evening > 0)
        light = mix(light, keys[3].disc,
                    k.evening * bell((x - keys[3].sx) / 520, (y - keys[3].sy) / 392) * .43f);
      float sun = high ? sat(2 * (z.radius - sqrtf(dx * dx + dy * dy)) + .5f) * z.amount
                       : sat(z.radius + .5f - sqrtf(dx * dx + dy * dy)) * z.amount;
      V disc = z.hue + mono(dust.luma() * .62f + dy * .033f);
      // At the registered instant return the unaltered source, including each printed fleck.
      V result = mix(light, disc, sun);
      float dist = sq(z.x - keys[2].sx) + sq(z.y - keys[2].sy);
      V tint = dist < .25f ? mix(a, result, smooth(dist * 4)) : result;
      if (sky >= 1 || k.exact == 1)
        return tint;
      return mix(mix(a, b, k.pig) * k.scale + k.lift, tint, sky);
    }
    V shade = mix(a, b, k.pig) * k.scale + k.lift;
    float shine = bell((x - (k.evening > 0 ? keys[3].sx : z.x)) / 648, (y - 560) / 270) * k.sunlit;
    V terrain = mix(shade, k.evening > 0 ? keys[3].disc : z.hue, shine * smooth((648 - y) / 112.f));
    if (water <= 0)
      return terrain;
    // Vary the position and width of the specular band, preserving incised wave marks.
    float depth = sat((y - 588.f) / 590.f);
    float streak = sat((a.luma() - (211 - 101 * depth) + 12) / 42);
    float glimmer = expf(-sq((x - z.x) / (width * (.57f + .78f * depth))));
    V river = shade;
    float baked =
        sat((a.r - a.b + 12 - 62 * (1 - depth)) / 68) * expf(-sq((x - 1332) / 230.f)) * (1 - k.exact);
    river = river + V{-47, -16, 12} * (baked * (1 - .48f * k.cool));
    river =
        mix(river, mix(z.hue, V{255, 246, 205}, .44f), glimmer * (.16f + streak * .74f) * z.glint);
    if (k.evening > 0) {
      float after = expf(-sq((x - keys[3].sx) / (width * (.57f + .78f * depth))));
      river = mix(river, mix(keys[3].disc, V{255, 246, 205}, .44f),
                  after * (.16f + streak * .74f) * keys[3].glint * k.evening);
    }
    return mix(terrain, river, water);
  }
};
struct Renderer {
  Scene &s;
  Field day, night;
  Renderer(Scene &scene)
      : s(scene), day(s.master, s.mask, s.north ? s.o["fieldWidth"].toInt() : 1,
                      s.north ? s.o["fieldHeight"].toInt() : 1),
        night(s.other, s.mask, s.north ? s.o["fieldWidth"].toInt() : 1,
              s.north ? s.o["fieldHeight"].toInt() : 1) {}
  QImage frame(float t, int w) {
    int h = w * 9 / 16;
    QImage out(w, h, QImage::Format_RGB32);
    int n = int(t) % 5;
    float f = smooth(t - int(t));
    Key a = s.keys[n], b = s.keys[(n + 1) % 5];
    const auto light = s.time(t);
    for (int y = 0; y < h; y++) {
      int j = s.crop + int((y + .5) * (s.H - 2 * s.crop) / h);
      QRgb *row = (QRgb *)out.scanLine(y);
      for (int x = 0; x < w; x++) {
        int i = int((x + .5) * s.W / w);
        V v;
        if (s.north) {
          v = s.boreal(i, j, a, day, night);
          if (f > 0)
            v = mix(v, s.boreal(i, j, b, day, night), f);
        } else
          v = s.inlet(i, j, light);
        row[x] = v.rgb();
      }
    }
    return out;
  }
};
int main(int argc, char **argv) {
  if (argc < 4)
    return 2;
  QString dir = argv[1], mode = argv[2], family = argv[3];
  if (family != "inlet" && family != "boreal")
    return 2;
  Scene scene(dir, family, mode == "masks");
  if (mode == "masks")
    return 0;
  if (mode == "uhd" && !scene.north) {
    scene.master = read(dir + "/masters/inlet-uhd.png");
    scene.other = read(dir + "/masters/ebb-uhd.png");
    scene.skyPlate = read(dir + "/masters/sky-uhd.png");
    for (auto image : {scene.master, scene.other, scene.skyPlate})
      if (image.size() != QSize(3840, 2400))
        qFatal("Invalid Inlet master");
    for (int n = 0; n < 5; n++) {
      auto light = scene.time(n);
      QImage full(3840, 2400, QImage::Format_RGB32);
      for (int y = 0; y < 2400; y++) {
        auto line = (QRgb *)full.scanLine(y);
        for (int x = 0; x < 3840; x++)
          line[x] = scene.inlet(x, y, light).rgb();
      }
      if (n == 2 && full != scene.master)
        qFatal("Golden anchor moved");
      QString name = "/inlet-" + scene.keys[n].name + ".png";
      if (!full.save(dir + "/tall" + name) ||
          !full.copy(0, 120, 3840, 2160).save(dir + "/uhd" + name))
        return 1;
    }
    return 0;
  }
  Renderer r(scene);
  if (mode == "plates") {
    for (int n = 0; n < 5; n++) {
      auto im = r.frame(n, scene.W);
      if (!im.save(dir + "/plates/" + family + "-" + scene.keys[n].name + ".png"))
        return 1;
    }
  } else if (mode == "video") {
    int frames = argc > 4 ? atoi(argv[4]) : 360;
    vector<vector<V>> basis(5);
    if (scene.north) {
      for (int k = 0; k < 5; k++) {
        basis[k].reserve(1280 * 720);
        for (int y = 0; y < 720; y++)
          for (int x = 0; x < 1280; x++) {
            V value{};
            for (int j = 0; j < 3; j++)
              for (int l = 0; l < 3; l++)
                value = value + scene.boreal(3 * x + l, 3 * y + j, scene.keys[k], r.day, r.night);
            basis[k].push_back(value * (1.f / 9));
          }
      }
    }
    for (int i = 0; i < frames; i++) {
      float t = float(5 * i) / frames;
      QImage im;
      if (scene.north) {
        im = QImage(1280, 720, QImage::Format_RGB32);
        auto row = reinterpret_cast<QRgb *>(im.bits());
        int a = int(t);
        float u = smooth(t - a);
        for (int j = 0; j < 1280 * 720; j++)
          row[j] = mix(basis[a][j], basis[(a + 1) % 5][j], u).rgb();
      } else
        im = r.frame(t, scene.W).scaled(1280, 720, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
      if (fwrite(im.constBits(), 1, im.sizeInBytes(), stdout) != size_t(im.sizeInBytes()))
        return 1;
    }
  } else
    return 2;
}
