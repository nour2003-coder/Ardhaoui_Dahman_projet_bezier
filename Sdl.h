
#ifndef SDL_HELPER_H
#define SDL_HELPER_H

#include <SDL3/SDL.h>

/**
 * @brief Gère une fenêtre SDL et son moteur de rendu.
 */
class Sdl
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;

public:
    /**
     * @brief Crée une fenêtre SDL et son moteur de rendu.
     */
    Sdl(const char* title, int width, int height);

    /**
     * @brief Libère les ressources SDL.
     */
    ~Sdl();

    /**
     * @brief Traite les événements de la fenêtre.
     */
    void processEvents();

    /**
     * @brief Efface la fenêtre.
     */
    void clear();

    /**
     * @brief Affiche l’image dessinée.
     */
    void present();

    /**
     * @brief Indique si la fenêtre est ouverte.
     */
    bool isRunning() const;

    /**
     * @brief Renvoie le moteur de rendu SDL.
     */
    SDL_Renderer* getRenderer() const;
};

#endif
