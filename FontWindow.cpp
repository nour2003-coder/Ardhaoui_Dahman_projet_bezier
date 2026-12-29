/**
 * @file FontWindow.cpp
 * @brief Implémentation de FontWindow.
 */
#include "FontWindow.h"
#include <stdexcept>
#include <vector>

FontWindow::FontWindow(const std::string& title, const Bitmap& bitmap,
                       int shift)
    : sdl_(title.c_str(), bitmap.getWidth(), bitmap.getHeight()),
      texture_(nullptr), open_(true)
{
    if (!sdl_.isRunning())
    {
        throw std::runtime_error("Cannot open the window " + title);
    }

    createTexture(bitmap);

    // Sans décalage, les fenêtres centrées se cacheraient l’une l’autre.
    int x = 0;
    int y = 0;
    if (SDL_GetWindowPosition(getWindow(), &x, &y))
    {
        SDL_SetWindowPosition(getWindow(), x + shift, y + shift);
    }
}

FontWindow::~FontWindow()
{
    SDL_DestroyTexture(texture_);
}

bool FontWindow::isOpen() const
{
    return open_;
}

SDL_WindowID FontWindow::getId() const
{
    return SDL_GetWindowID(getWindow());
}

void FontWindow::draw()
{
    sdl_.clear();
    SDL_RenderTexture(sdl_.getRenderer(), texture_, nullptr, nullptr);
    sdl_.present();
}

void FontWindow::close()
{
    SDL_HideWindow(getWindow());
    open_ = false;
}

SDL_Window* FontWindow::getWindow() const
{
    return SDL_GetRenderWindow(sdl_.getRenderer());
}

void FontWindow::createTexture(const Bitmap& bitmap)
{
    std::vector<Uint8> colors; // Quatre octets par pixel : R, V, B et alpha.

    for (int y = 0; y < bitmap.getHeight(); ++y)
    {
        for (int x = 0; x < bitmap.getWidth(); ++x)
        {
            const Pixel color = bitmap.getPixel(x, y);
            const Uint8 red = color == Pixel::Black ? 0 : 255;
            const Uint8 other = color == Pixel::White ? 255 : 0;

            colors.insert(colors.end(), {red, other, other, 255});
        }
    }

    texture_ = SDL_CreateTexture(sdl_.getRenderer(), SDL_PIXELFORMAT_RGBA32,
                                 SDL_TEXTUREACCESS_STATIC,
                                 bitmap.getWidth(), bitmap.getHeight());
    if (texture_ == nullptr
        || !SDL_UpdateTexture(texture_, nullptr, colors.data(),
                              4 * bitmap.getWidth()))
    {
        const std::string message = SDL_GetError();
        SDL_DestroyTexture(texture_);
        throw std::runtime_error("Cannot create the texture: " + message);
    }
}
