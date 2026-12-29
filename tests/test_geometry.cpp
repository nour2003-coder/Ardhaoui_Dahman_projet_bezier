/**
 * @file test_geometry.cpp
 * @brief Tests géométriques sans SDL ; écrit aussi alphabet.pgm.
 */
#include "../GlyphFactory.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static int failures = 0;

static void check(bool ok, const std::string& name)
{
    if (!ok)
    {
        std::cerr << "FAIL: " << name << '\n';
        ++failures;
    }
}

static bool near(const Point& a, const Point& b)
{
    return Point::distance(a, b) < 1e-9;
}

static void testCurve()
{
    const BezierCurve curve({0, 0}, {50, 100}, {100, 0});
    check(near(curve.evaluate(0.0), {0, 0}), "start point");
    check(near(curve.evaluate(1.0), {100, 0}), "end point");
    check(near(curve.evaluate(0.5), {50, 50}), "middle point");
    check(curve.sample(10).size() == 11, "uniform sample size");
    check(curve.sample(0).empty(), "invalid segment count");
    check(curve.flatten(0.0).empty(), "invalid tolerance");

    const std::vector<Point> points = curve.flatten(0.5);
    check(near(points.front(), {0, 0}), "flatten start");
    check(near(points.back(), {100, 0}), "flatten end");
    for (std::size_t i = 1; i < points.size(); ++i)
    {
        check(Point::distance(points[i - 1], points[i]) <= 1.0, "step size");
    }
}

static void testGlyphs()
{
    for (char c = 'A'; c <= 'Z'; ++c)
    {
        const Glyph glyph = GlyphFactory::create(c);
        const std::string name(1, c);
        check(glyph.getCharacter() == c, name + " character");
        check(!glyph.getContours().empty(), name + " has contours");

        for (const Contour& contour : glyph.getContours())
        {
            const std::vector<Point> points = contour.flatten(0.5);
            check(near(points.front(), points.back()), name + " closed");
            for (const Point& p : points)
            {
                check(p.x >= 0 && p.x <= glyph.getWidth()
                      && p.y >= 0 && p.y <= glyph.getHeight(),
                      name + " inside box");
            }
        }
    }

    bool thrown = false;
    try { GlyphFactory::create('a'); }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "lowercase rejected");
}

static void writePreview()
{
    const int width = 700, height = 560;
    std::vector<unsigned char> image(width * height, 255);

    for (int i = 0; i < 26; ++i)
    {
        const Glyph glyph = GlyphFactory::create(static_cast<char>('A' + i));
        for (const Contour& contour : glyph.getContours())
        {
            for (const Point& p : contour.flatten(0.4))
            {
                const int x = static_cast<int>(std::lround(p.x)) + i % 7 * 100;
                const int y = static_cast<int>(std::lround(p.y)) + i / 7 * 140;
                image[y * width + x] = 0;
            }
        }
    }

    std::ofstream file("alphabet.pgm", std::ios::binary);
    file << "P5\n" << width << ' ' << height << "\n255\n";
    file.write(reinterpret_cast<const char*>(image.data()), image.size());
}

int main()
{
    testCurve();
    testGlyphs();
    writePreview();
    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
