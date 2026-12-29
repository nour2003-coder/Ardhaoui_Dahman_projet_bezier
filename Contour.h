/**
 * @file Contour.h
 * @brief Contour fermé formé de courbes de Bézier.
 */
#ifndef CONTOUR_H
#define CONTOUR_H

#include "BezierCurve.h"
#include <vector>

/** @brief Un contour de glyphe (bord extérieur ou trou). */
class Contour
{
private:
    std::vector<BezierCurve> segments;
    bool hole;

public:
    /** @brief Construit un contour vide. */
    explicit Contour(bool isHole = false);

    /** @brief Ajoute une courbe quadratique. */
    void addCurve(const BezierCurve& curve);
    /** @brief Ajoute un segment (point de contrôle en son milieu). */
    void addLine(const Point& start, const Point& end);


    /** @brief Échantillonnage uniforme de chaque courbe. */
    std::vector<Point> sample(int numberOfSegments) const;

    /** @brief Ligne brisée adaptative (de Casteljau) de tout le contour. */
    std::vector<Point> flatten(double tolerance) const;

    /** @brief Vrai si le contour délimite un trou. */
    bool isHole() const;
};

#endif