/**
 * @file BezierCurve.h
 * @brief Courbe de Bézier quadratique.
 */
#ifndef BEZIERCURVE_H
#define BEZIERCURVE_H
#include <vector>
#include "Point.h"
/** @brief Courbe de Bézier quadratique : deux extrémités et un point de contrôle. */
class BezierCurve
{
private:
    Point p0;
    Point p1;
    Point p2;

public:

    /** @brief Construit une courbe (départ, point de contrôle, arrivée). */
    BezierCurve(const Point& start,
                const Point& control,
                const Point& end);
    /** @brief Point de paramètre t dans [0, 1] (de Casteljau). */
    Point evaluate(double t) const;
    /** @brief Échantillonnage uniforme : numberOfSegments + 1 points. */
    std::vector<Point> sample(int numberOfSegments) const;

    /**
     * @brief Subdivision récursive de de Casteljau.
     * @param tolerance Arrêt quand les points de contrôle consécutifs sont assez proches.
     * @return Points du départ à l’arrivée ; vide si tolerance <= 0.
     */
    std::vector<Point> flatten(double tolerance) const;

private:
    /** @brief Ajoute les points qui suivent le point de départ. */
    void subdivide(double tolerance, int depth,
                   std::vector<Point>& points) const;
};

#endif