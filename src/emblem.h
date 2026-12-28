#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <vector>
#include "emblem_paths.h"

// One projected Earth, for both the desktop icon and the Direct2D toolbar.
// The meridians, parallels and coasts share an orthographic projection.
namespace emblem {
inline constexpr int sizes[] = {16, 20, 24, 28, 32, 40, 44, 48, 56, 64, 72, 80, 96, 128, 256};
struct Tint {
    double r, g, b;
};
inline Tint mix(Tint a, Tint b, double k) {
    return {a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k};
}
inline std::vector<std::uint32_t> render(int side, bool premultiply = false, bool shell = false) {
    // Keep the live toolbar pixel-identical. Even a 16 px shell icon uses
    // the 36 px toolbar's coast geometry, colour, rim and stroke ratios.
    // Rasterize at the requested resolution rather than resampling a bitmap.
    const int style = shell ? std::max(36, side) : side;
    const int ss = side < 64 ? 16 : 6;
    const int w = side * ss;
    const double pitch = 2. / w;
    const double outer = 1 - std::max(.024, 1.65 / style);
    const bool twin = side >= 64;
    const double inset = outer - .040;
    const double edge = std::max(.0045, .68 / style);
    const bool fine = side >= 96;
    const auto* points = fine ? atlas : style > 28 ? badge : tiny;
    const auto count = fine ? std::size(atlas) : style > 28 ? std::size(badge) : std::size(tiny);
    std::vector<std::vector<int>> cuts(w);
    std::vector<unsigned char> gilded(w * w);
    // Bin intersections by row and rasterize a narrow round stroke. Breaks
    // separate rings, including islands. No coast joins cross the disc.
    for (std::size_t i = 1; i < count; ++i) {
        Point p = points[i - 1], q = points[i];
        if (p.y == 20000 || q.y == 20000)
            continue;
        double x0 = (1 + p.x * .0001) / pitch - .5, y0 = (1 + p.y * .0001) / pitch - .5;
        double x1 = (1 + q.x * .0001) / pitch - .5, y1 = (1 + q.y * .0001) / pitch - .5;
        double dx = x1 - x0, dy = y1 - y0, len = dx * dx + dy * dy;
        if (!len)
            continue;
        const double h = edge / pitch;
        int left = std::max(0, int(std::ceil(std::min(x0, x1) - h)));
        int right = std::min(w - 1, int(std::floor(std::max(x0, x1) + h)));
        int top = std::max(0, int(std::ceil(std::min(y0, y1) - h)));
        int bottom = std::min(w - 1, int(std::floor(std::max(y0, y1) + h)));
        for (int j = top; j <= bottom; ++j) {
            if ((y0 > j) != (y1 > j))
                cuts[j].push_back(int(std::ceil(x0 + (j - y0) * dx / dy)));
            for (int k = left; k <= right; ++k) {
                double t = std::clamp(((k - x0) * dx + (j - y0) * dy) / len, 0., 1.);
                auto u = k - x0 - t * dx, v = j - y0 - t * dy;
                if (u * u + v * v <= h * h)
                    gilded[j * w + k] = 1;
            }
        }
    }
    std::vector<std::uint32_t> result(side * side);
    struct Acc {
        double r, g, b;
        int count;
    };
    std::vector<Acc> sums(side);
    const double angle = latitude * 3.141592653589793 / 180;
    const double sn = std::sin(angle), cs = std::cos(angle);
    for (int j = 0; j < w; ++j) {
        auto& line = cuts[j];
        std::sort(line.begin(), line.end());
        std::size_t cursor = 0;
        double y = (j + .5) * pitch - 1;
        for (int i = 0; i < w; ++i) {
            double x = (i + .5) * pitch - 1;
            double r = std::sqrt(x * x + y * y);
            if (r >= 1)
                continue;
            while (cursor < line.size() && line[cursor] <= i)
                ++cursor;
            bool ground = (cursor & 1) != 0;
            double z = std::sqrt(1 - r * r);
            double shine = std::clamp(.19 + .76 * z - .24 * x - .33 * y, 0., 1.);
            Tint gold = mix({180, 127, 65}, {255, 230, 167}, std::clamp(.56 - .38 * x - .38 * y, 0., 1.));
            Tint c = mix({5, 15, 30}, {16, 48, 67}, shine);
            if (r >= outer)
                c = gold;
            else if (twin && std::abs(r - inset) < .005)
                c = mix(c, gold, .86);
            else if (r < (twin ? inset - .005 : outer - .006)) {
                if (ground) {
                    Tint light = style < 32 ? Tint{163, 204, 180} : Tint{89, 158, 151};
                    c = mix({25, 76, 82}, light, shine);
                }
                if (side >= 56) {
                    // Angular spacing of thirty degrees. Compare distances
                    // to meridian planes and to constant latitude circles.
                    const double v = z * cs + y * sn, u = z * sn - y * cs;
                    const double a = std::abs(x), b = std::abs(v);
                    double gap =
                        std::min({a, b, std::abs(.8660254 * a - .5 * b), std::abs(.5 * a - .8660254 * b),
                                  std::abs(u), std::abs(std::abs(u) - .5), std::abs(std::abs(u) - .8660254)});
                    if (gap < std::max(.0019, .31 / side))
                        c = mix(c, {166, 213, 206}, ground ? .14 : .25);
                }
                if (gilded[j * w + i] && r < (twin ? inset - .015 : outer - .013))
                    c = mix(gold, {255, 237, 192}, .32);
            }
            auto& sum = sums[i / ss];
            sum.r += c.r;
            sum.g += c.g;
            sum.b += c.b;
            ++sum.count;
        }
        if ((j + 1) % ss)
            continue;
        for (int i = 0; i < side; ++i) {
            auto& a = sums[i];
            if (!a.count)
                continue;
            auto chan = [&](double value) {
                return std::uint32_t(value / (premultiply ? ss * ss : a.count) + .5);
            };
            auto alpha = std::uint32_t(255. * a.count / (ss * ss) + .5);
            result[(j / ss) * side + i] = (alpha << 24) | (chan(a.r) << 16) | (chan(a.g) << 8) | chan(a.b);
            a = {};
        }
    }
    return result;
}
} // namespace emblem
