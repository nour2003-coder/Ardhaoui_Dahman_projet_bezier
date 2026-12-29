/**
 * @file Application.cpp
 * @brief Implémentation de Application.
 */
#include "Application.h"

void Application::addFont(const std::string& title, const Font& font)
{
    const int columns = 7;
    const int shift = 40 * static_cast<int>(windows_.size());

    windows_.push_back(std::make_shared<FontWindow>(
        title, font.renderAlphabet(columns), shift));
}

void Application::run()
{
    const int waitMilliseconds = 50;

    while (hasOpenWindow())
    {
        for (const std::shared_ptr<FontWindow>& window : windows_)
        {
            if (window->isOpen())
            {
                window->draw();
            }
        }

        // L’attente évite d’occuper le processeur, les images étant fixes.
        SDL_Event event;
        if (SDL_WaitEventTimeout(&event, waitMilliseconds))
        {
            do
            {
                handleEvent(event);
            }
            while (SDL_PollEvent(&event));
        }
    }
}

void Application::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_QUIT
        || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
    {
        closeAll();
    }
    else if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
    {
        for (const std::shared_ptr<FontWindow>& window : windows_)
        {
            if (window->getId() == event.window.windowID)
            {
                window->close();
            }
        }
    }
}

void Application::closeAll()
{
    for (const std::shared_ptr<FontWindow>& window : windows_)
    {
        window->close();
    }
}

bool Application::hasOpenWindow() const
{
    for (const std::shared_ptr<FontWindow>& window : windows_)
    {
        if (window->isOpen())
        {
            return true;
        }
    }

    return false;
}
