#ifndef TEXTURE_H
#define TEXTURE_H

#include "OpenGLObjects/TEX.hpp"
#include "uiproperties.hpp"
#include <filesystem>
#include <optional>

class AssetManager;

class Texture2D {
public:
    /// <summary>
    /// Creates an empty texture
    /// </summary>
    /// <param name="width">The width of the empty texture</param>
    /// <param name="height">The height of the empty texture</param>
    /// <param name="format">The internal format of the empty texture (GL_RGB,
    /// GL_RGBA, etc.)</param> <param name="wrapOption">The texture wrapping
    /// option</param> <param name="filterOption">The texture filtering
    /// option</param>
    Texture2D(int width, int height, GLenum format,
              GLenum wrapOption = GL_REPEAT, GLenum filterOption = GL_NEAREST);

    /// <summary>
    /// Loads an RGBA image from an image file
    /// </summary>
    /// <param name="filePath">The path of the image file to load</param>
    /// <param name="srgba">Whether the image should be in the sRGB colour
    /// space</param> <param name="wrapOption">The texture wrapping
    /// option</param> <param name="filterOption">The texture filtering
    /// option</param>
    Texture2D(const std::filesystem::path& filePath, bool srgba = true,
              GLenum wrapOption = GL_REPEAT, GLenum filterOption = GL_NEAREST);

    static Texture2D fromAssetFile(const std::filesystem::path& filePath,
                                   UIProperties&                metaProperties,
                                   const AssetManager&          assetManager);

    void updateFromProperties(UIProperties&       properties,
                              const AssetManager& assetManager);

    UIProperties assetSaveToMetadata(const std::filesystem::path& path);

    /// <summary>
    /// Binds this texture to a specific texture unit
    /// </summary>
    /// <param name="unit">The texture unit to bind to (0, 1, etc.)</param>
    void bind(unsigned int unit) const;

    /// <summary>
    /// Gets the file path of the image this texture was loaded from. Returns
    /// the empty string if this texture was not loaded from an image file
    /// </summary>
    const std::filesystem::path& getFilePath() const;

    void resize(int width, int height) const;

    GLenum getFormat() const {
        return mFormat;
    }

    operator unsigned int() {
        return mTEX;
    }

    operator const unsigned int() const {
        return mTEX;
    }

private:
    TEX                   mTEX;
    std::filesystem::path mFilePath;
    GLenum                mFormat;

private:
    void create(const std::filesystem::path& filePath, bool srgba = true,
                GLenum wrapOption   = GL_REPEAT,
                GLenum filterOption = GL_NEAREST);
};

#endif