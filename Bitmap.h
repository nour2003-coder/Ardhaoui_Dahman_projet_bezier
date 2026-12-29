/**
 * @file Bitmap.h
 * @brief Grille de pixels dans laquelle les caractères sont dessinés.
 */
#ifndef BITMAP_H
#define BITMAP_H

#include <cstddef>
#include <ostream>
#include <vector>

/** @brief Couleurs possibles d’un pixel. */
enum class Pixel
{
    White, /**< Fond. */
    Black, /**< Caractère. */
    Red    /**< Contour extérieur. */
};

/** @brief Rectangle de pixels, l’origine étant en haut à gauche. */
class Bitmap
{
private:
    int width_;
    int height_;
    std::vector<Pixel> pixels_; /**< Pixels rangés ligne par ligne. */

public: // structors
    /**
     * @brief Construit un bitmap entièrement blanc.
     * @throws std::invalid_argument si une dimension n’est pas positive.
     */
    Bitmap(int width, int height);

public: // getters
    /** @brief Renvoie la largeur en pixels. */
    int getWidth() const;

    /** @brief Renvoie la hauteur en pixels. */
    int getHeight() const;

    /** @brief Indique si (x, y) est dans le bitmap. */
    bool contains(int x, int y) const;

    /**
     * @brief Renvoie la couleur du pixel (x, y).
     * @throws std::out_of_range si le pixel est hors du bitmap.
     */
    Pixel getPixel(int x, int y) const;

public: // setters
    /**
     * @brief Change la couleur du pixel (x, y).
     * @throws std::out_of_range si le pixel est hors du bitmap.
     */
    void setPixel(int x, int y, Pixel color);

    /**
     * @brief Copie un autre bitmap, son coin supérieur gauche étant en (x, y).
     * @throws std::out_of_range si l’autre bitmap dépasse de celui-ci.
     */
    void paste(const Bitmap& other, int x, int y);

private:
    /** @brief Renvoie l’indice du pixel (x, y) dans pixels_. */
    std::size_t index(int x, int y) const;
};

/** @brief Affiche le bitmap en texte : '.' blanc, '#' noir, 'o' rouge. */
std::ostream& operator<<(std::ostream& stream, const Bitmap& bitmap);

#endif
