#pragma once
#include "../Tile/AtlasTiles.h"

class TextureManager
{
private:
    AtlasTiles atlas{};
    
public:
    TextureManager();
    void descargar();

    // Evita copiar el dueño de la textura
    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;
    
    const AtlasTiles* getAltas() const;
};
