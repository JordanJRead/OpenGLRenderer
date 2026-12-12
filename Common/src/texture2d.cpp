#include "texture2d.hpp"
#include <string_view>
#define STB_IMAGE_IMPLEMENTATION
#include "assetmanager.hpp"
#include "stb/stb_image.h"
#include <iostream>

Texture2D::Texture2D(int width, int height, GLenum format, GLenum wrapOption,
                     GLenum filterOption)
: mFormat{ format } {
    bind(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapOption);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapOption);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterOption);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterOption);

    glTexImage2D(GL_TEXTURE_2D, 0, mFormat, width, height, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, nullptr);
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
}

// TODO use std::filesystem::path
Texture2D::Texture2D(const std::filesystem::path& filePath, bool srgba,
                     GLenum wrapOption, GLenum filterOption) {
    create(filePath, srgba, wrapOption, filterOption);
}

void Texture2D::create(const std::filesystem::path& filePath, bool srgba,
                       GLenum wrapOption, GLenum filterOption) {
    mFilePath = filePath;
    stbi_set_flip_vertically_on_load(false);
    int            width, height, sourceChannels;
    unsigned char* data = stbi_load(filePath.string().c_str(), &width, &height,
                                    &sourceChannels, 4);

    if (!data) {
        std::cerr << "Error loading file " << filePath
                  << ". Reason: " << stbi_failure_reason() << "\n";
    }

    bind(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapOption);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapOption);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                    GL_LINEAR_MIPMAP_LINEAR);

    mFormat = srgba ? GL_SRGB8_ALPHA8 : GL_RGBA;

    glTexImage2D(GL_TEXTURE_2D, 0, mFormat, width, height, 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(data);
}

Texture2D Texture2D::fromAssetFile(const std::filesystem::path& imagePath,
                                   UIProperties&                metaProperties,
                                   const AssetManager&          assetManager) {
    return Texture2D{
        imagePath.string(),
        metaProperties.getOrCreate<UIProperty::Type::bool_type>("srgb", true),
        // properties.getOrCreate<UIProperty::Type::wrap_type>("wrapping"),
        // properties.getOrCreate<UIProperty::Type::filter_type>("filtering")
    };
}

void Texture2D::updateFromProperties(UIProperties&       properties,
                                     const AssetManager& assetManager) {
    bool useSRGB{ properties.getOrCreate<UIProperty::Type::bool_type>(
      "srgb", mFormat == GL_SRGB8_ALPHA8) };

    if (useSRGB == (mFormat == GL_SRGB8_ALPHA8)) {
        return;
    }

    create(mFilePath, useSRGB);
}

UIProperties Texture2D::assetSaveToMetadata(const std::filesystem::path& path) {
    UIProperties metaProperties;
    metaProperties.getOrCreate<UIProperty::Type::bool_type>(
      "srgb", mFormat == GL_SRGB8_ALPHA8);
    return metaProperties;
}

void Texture2D::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, mTEX);
}

const std::filesystem::path& Texture2D::getFilePath() const {
    return mFilePath;
}

void Texture2D::resize(int width, int height) const {
    bind(GL_TEXTURE_2D);
    glTexImage2D(GL_TEXTURE_2D, 0, mFormat, width, height, 0, GL_RGB,
                 GL_UNSIGNED_BYTE, nullptr);
}