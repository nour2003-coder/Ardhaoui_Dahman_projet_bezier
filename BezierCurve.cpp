#include "BezierCurve.h"
/**
 * @file BezierCurve.cpp
 * @brief Implémentation de BezierCurve.
 */
BezierCurve::BezierCurve(const Point& start,
                         const Point& control,
                         const Point& end)
    
{
    p0=start;
    p1=control;
    p2=end;
}

Point BezierCurve::evaluate(double t) const
{
   
    Point a = Point::interpolate(p0, p1, t);
    Point b = Point::interpolate(p1, p2, t);

    return Point::interpolate(a, b, t);
}
std::vector<Point> BezierCurve::sample(int numberOfSegments) const
{
    std::vector<Point> points;

    if (numberOfSegments < 1)
    {
        return points;
    }

    for (int i = 0; i <= numberOfSegments; ++i)
    {
        double t = static_cast<double>(i) / numberOfSegments;
        points.push_back(evaluate(t));
    }

    return points;
}

std::vector<Point> BezierCurve::flatten(double tolerance) const
{
    if (tolerance <= 0.0)
    {
        return {};
    }

    std::vector<Point> points{p0};
    subdivide(tolerance, 16, points);
    return points;
}

void BezierCurve::subdivide(double tolerance, int depth,
                            std::vector<Point>& points) const
{
    if (depth == 0 || (Point::distance(p0, p1) <= tolerance
                       && Point::distance(p1, p2) <= tolerance))
    {
        points.push_back(p2);
        return;
    }

    const Point a = Point::midpoint(p0, p1);
    const Point b = Point::midpoint(p1, p2);
    const Point middle = Point::midpoint(a, b);

    BezierCurve(p0, a, middle).subdivide(tolerance, depth - 1, points);
    BezierCurve(middle, b, p2).subdivide(tolerance, depth - 1, points);
}
