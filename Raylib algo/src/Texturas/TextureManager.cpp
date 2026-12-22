#include "TextureManager.h"

TextureManager::TextureManager()
{
    atlas.sprite = LoadTexture("assets/tiles/atlas_tiles.png");
    if (atlas.sprite.id != 0) SetTextureFilter(atlas.sprite, TEXTURE_FILTER_POINT);
}

const AtlasTiles* TextureManager::getAltas() const
{
    return &this->atlas;
}

void TextureManager::descargar()
{
    if (atlas.sprite.id != 0)
    {
        UnloadTexture(atlas.sprite);
        atlas.sprite = {};
    }
}