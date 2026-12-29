
/**
 * @file GlyphFactory.h
 * @brief Définition des lettres majuscules de A à Z.
 */
#ifndef GLYPHFACTORY_H
#define GLYPHFACTORY_H

#include "Glyph.h"


/** @brief Construit les glyphes dans une boîte de 100 x 140. */
class GlyphFactory
{
public:
    /**
     * @brief Renvoie le glyphe d’une lettre majuscule.
     * @throws std::invalid_argument si letter n’est pas entre A et Z.
     */
    static Glyph create(char letter);

    /** @name Un constructeur par lettre */
    ///@{
    static Glyph createO();
    static Glyph createA();
    static Glyph createB();
    static Glyph createC();
    static Glyph createD();
    static Glyph createE();
    static Glyph createF();
    static Glyph createG();
    static Glyph createH();
    static Glyph createI();
    static Glyph createJ();
    static Glyph createK();
    static Glyph createL();
    static Glyph createM();
    static Glyph createN();
    static Glyph createP();
    static Glyph createQ();
    static Glyph createR();
    static Glyph createS();
    static Glyph createT();
    static Glyph createU();
    static Glyph createV();
    static Glyph createW();
    static Glyph createX();
    static Glyph createY();
    static Glyph createZ();
    ///@}

private:
    static Contour qOuter();   /**< Contour extérieur du Q. */
    static Contour qInner();   /**< Trou du Q. */
    static void sLower(Contour& outer); /**< Première moitié du S. */
    static void sUpper(Contour& outer); /**< Seconde moitié du S. */
};

#endif
