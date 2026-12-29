/**
 * @file Application.h
 * @brief Gestion commune des fenêtres du programme.
 */
#ifndef APPLICATION_H
#define APPLICATION_H

#include "Font.h"
#include "FontWindow.h"
#include <memory>
#include <string>
#include <vector>

/** @brief Affiche une fenêtre par police et traite leurs événements. */
class Application
{
private:
    std::vector<std::shared_ptr<FontWindow>> windows_;

public:
    /**
     * @brief Ouvre une fenêtre qui montre l’alphabet d’une police.
     * @throws std::runtime_error si SDL échoue.
     */
    void addFont(const std::string& title, const Font& font);

    /** @brief Affiche les fenêtres jusqu’à ce qu’elles soient toutes fermées. */
    void run();

private:
    /**
     * @brief Traite un événement.
     *
     * Une croix ferme sa fenêtre ; la touche Échap les ferme toutes.
     */
    void handleEvent(const SDL_Event& event);

    /** @brief Ferme toutes les fenêtres. */
    void closeAll();

    /** @brief Indique si au moins une fenêtre est ouverte. */
    bool hasOpenWindow() const;
};

#endif
