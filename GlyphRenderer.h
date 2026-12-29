
#ifndef GLYPH_RENDERER_H
#define GLYPH_RENDERER_H

#include "Contour.h"
#include <SDL3/SDL.h>

/**
 * @brief Dessine les contours des glyphes avec SDL3.
 */
class GlyphRenderer
{
public:
    /**
     * @brief Dessine un contour à partir des points échantillonnés.
     * @param renderer Moteur de rendu SDL.
     * @param contour Contour à dessiner.
     * @param subdivisions Nombre de subdivisions par courbe.
     * @param scale Facteur d’échelle.
     * @param offsetX Position horizontale à l’écran.
     * @param offsetY Position verticale à l’écran.
     */
    static void drawContour(
        SDL_Renderer* renderer,
        const Contour& contour,
        int subdivisions,
        float scale,
        float offsetX,
        float offsetY
    );
};

#endif
