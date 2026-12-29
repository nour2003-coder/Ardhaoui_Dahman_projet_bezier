/**
 * @file FontWindow.h
 * @brief Fenêtre affichant un bitmap.
 */
#ifndef FONTWINDOW_H
#define FONTWINDOW_H

#include "Bitmap.h"
#include "Sdl.h"
#include <string>

/** @brief Fenêtre de la taille d’un bitmap, affiché sans mise à l’échelle. */
class FontWindow
{
private:
    Sdl sdl_;
    SDL_Texture* texture_; /**< Copie du bitmap pour la carte graphique. */
    bool open_;

public: // structors
    /**
     * @brief Ouvre une fenêtre.
     * @param title Titre de la fenêtre.
     * @param bitmap Image à afficher.
     * @param shift Décalage par rapport au centre de l’écran, en pixels.
     * @throws std::runtime_error si SDL échoue.
     */
    FontWindow(const std::string& title, const Bitmap& bitmap, int shift);

    /** @brief Libère la texture, puis la fenêtre. */
    ~FontWindow();

    /** @brief Copie interdite : la texture n’a qu’un propriétaire. */
    FontWindow(const FontWindow& other) = delete;

    /** @brief Affectation interdite, pour la même raison. */
    FontWindow& operator=(const FontWindow& other) = delete;

public: // getters
    /** @brief Indique si la fenêtre est encore affichée. */
    bool isOpen() const;

    /** @brief Renvoie l’identifiant SDL de la fenêtre. */
    SDL_WindowID getId() const;

public:
    /** @brief Redessine le contenu de la fenêtre. */
    void draw();

    /**
     * @brief Ferme la fenêtre pour l’utilisateur.
     *
     * Elle est seulement cachée : le destructeur de Sdl arrête toute la
     * bibliothèque, ce qui fermerait aussi les autres fenêtres.
     */
    void close();

private:
    /** @brief Renvoie la fenêtre SDL. */
    SDL_Window* getWindow() const;

    /** @brief Crée la texture à partir du bitmap. */
    void createTexture(const Bitmap& bitmap);
};

#endif
