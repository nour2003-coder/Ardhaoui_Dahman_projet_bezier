/**
 * @file test_rendering.cpp
 * @brief Tests du rendu sans SDL ; écrit aussi police1.ppm à police3.ppm.
 */
#include "../BorderedFont.h"
#include "../FilledFont.h"
#include "../OutlineFont.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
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

/** @brief Compte les zones blanches (4-connexité) ; le fond en est une. */
static int countWhiteAreas(Bitmap bitmap)
{
    int areas = 0;

    for (int y = 0; y < bitmap.getHeight(); ++y)
    {
        for (int x = 0; x < bitmap.getWidth(); ++x)
        {
            if (bitmap.getPixel(x, y) != Pixel::White)
            {
                continue;
            }
            ++areas;
            std::vector<std::pair<int, int>> stack{{x, y}};
            while (!stack.empty())
            {
                const std::pair<int, int> p = stack.back();
                stack.pop_back();
                if (bitmap.contains(p.first, p.second)
                    && bitmap.getPixel(p.first, p.second) == Pixel::White)
                {
                    bitmap.setPixel(p.first, p.second, Pixel::Black);
                    stack.push_back({p.first + 1, p.second});
                    stack.push_back({p.first - 1, p.second});
                    stack.push_back({p.first, p.second + 1});
                    stack.push_back({p.first, p.second - 1});
                }
            }
        }
    }

    return areas;
}

static void testBitmap()
{
    Bitmap bitmap(3, 2);
    bitmap.setPixel(1, 0, Pixel::Black);
    bitmap.setPixel(2, 1, Pixel::Red);
    std::ostringstream stream;
    stream << bitmap;
    check(stream.str() == ".#.\n..o\n", "bitmap content");

    bool thrown = false;
    try { bitmap.setPixel(3, 0, Pixel::Black); }
    catch (const std::out_of_range&) { thrown = true; }
    check(thrown, "pixel outside rejected");

    thrown = false;
    try { Bitmap(0, 5); }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "empty bitmap rejected");
}

static void testBorder()
{
    Bitmap bitmap(7, 7);
    bitmap.setPixel(3, 3, Pixel::Black);
    Rasterizer::addBorder(bitmap, 2);
    std::ostringstream stream;
    stream << bitmap;
    check(stream.str() == ".......\n...o...\n..ooo..\n.oo#oo.\n"
                          "..ooo..\n...o...\n.......\n", "border shape");
}

static void testSquare()
{
    Glyph square('#', 10, 10);
    Contour outer;
    outer.addLine({1, 1}, {9, 1});
    outer.addLine({9, 1}, {9, 9});
    outer.addLine({9, 9}, {1, 9});
    outer.addLine({1, 9}, {1, 1});
    square.addContour(outer);

    const Rasterizer rasterizer(1.0, 0);
    Bitmap outline = rasterizer.createBitmap(square);
    Bitmap filled = outline;
    rasterizer.drawOutline(square, outline);
    rasterizer.fill(square, filled);
    rasterizer.drawOutline(square, filled);

    for (int y = 0; y < 11; ++y)
    {
        for (int x = 0; x < 11; ++x)
        {
            const bool inside = x >= 1 && x <= 9 && y >= 1 && y <= 9;
            const bool edge = inside && (x == 1 || x == 9 || y == 1 || y == 9);
            check((outline.getPixel(x, y) == Pixel::Black) == edge, "outline");
            check((filled.getPixel(x, y) == Pixel::Black) == inside, "fill");
        }
    }
}

static void testLetter(char letter, double scale)
{
    const std::string name = std::string(1, letter) + " x"
                             + std::to_string(scale);
    const Bitmap outline = OutlineFont(scale, 4).render(letter);
    const Bitmap filled = FilledFont(scale, 4).render(letter);
    const Bitmap bordered = BorderedFont(scale, 4).render(letter);
    const std::string holed = "ADOPQR";
    const int holes = letter == 'B' ? 2
                      : holed.find(letter) != std::string::npos ? 1 : 0;

    check(countWhiteAreas(filled) == 1 + holes, name + " holes");
    check(countWhiteAreas(outline) == 2 + holes, name + " closed outline");

    for (int y = 0; y < filled.getHeight(); ++y)
    {
        for (int x = 0; x < filled.getWidth(); ++x)
        {
            const bool black = filled.getPixel(x, y) == Pixel::Black;
            check(outline.getPixel(x, y) != Pixel::Red
                  && filled.getPixel(x, y) != Pixel::Red, name + " no red");
            check(black || outline.getPixel(x, y) == Pixel::White,
                  name + " outline inside fill");
            check((bordered.getPixel(x, y) == Pixel::Black) == black,
                  name + " border keeps letter");
        }
    }
}

static void writePreview(const Font& font, const std::string& fileName)
{
    const Bitmap bitmap = font.renderAlphabet(7);
    std::ofstream file(fileName, std::ios::binary);

    file << "P6\n" << bitmap.getWidth() << ' ' << bitmap.getHeight()
         << "\n255\n";
    for (int y = 0; y < bitmap.getHeight(); ++y)
    {
        for (int x = 0; x < bitmap.getWidth(); ++x)
        {
            const Pixel color = bitmap.getPixel(x, y);
            const char other = static_cast<char>(color == Pixel::White ? 255 : 0);
            file.put(static_cast<char>(color == Pixel::Black ? 0 : 255));
            file.put(other);
            file.put(other);
        }
    }
}

int main()
{
    testBitmap();
    testBorder();
    testSquare();
    for (char letter = 'A'; letter <= 'Z'; ++letter)
    {
        testLetter(letter, 1.0);
        testLetter(letter, 0.7);
        testLetter(letter, 2.5);
    }
    writePreview(OutlineFont(1.0, 4), "police1.ppm");
    writePreview(FilledFont(1.0, 4), "police2.ppm");
    writePreview(BorderedFont(1.0, 4), "police3.ppm");
    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
