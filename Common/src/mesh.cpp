#include "mesh.hpp"
#include "assetmanager.hpp"
#include "uiproperties.hpp"
#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <span>

template <bool SwapBytes, typename ResultType>
ResultType bytesToValue(std::span<std::byte, sizeof(ResultType)> bytes) {
    if constexpr (SwapBytes) {
        for (size_t i{ 0 }; i < sizeof(ResultType) / 2; ++i) {
            std::swap(bytes[i], bytes[sizeof(ResultType) - 1 - i);
        }
    }
    return *(ResultType*)(bytes.data())
}

Mesh Mesh::fromAssetFile(const std::filesystem::path& filePath,
                         const UIProperties&          metaProperties,
                         const AssetManager&          assetManager) {
    static_assert(std::endian::native == std::endian::big
                    || std::endian::native == std::endian::little,
                  "Your machine must have consistent endianness!");
    constexpr bool bigEndian{ std::endian::native == std::endian::big };
    constexpr bool swapEndian{ !bigEndian };

    // The file uses big endian
    std::ifstream file{ filePath, std::ios::binary };

    /*
    Format is:
    vertexDataCount: int, vertexIndexCount: int, vertexAttributeCount: int,
    vertexData: N float, vertexIndices: N uints, vertexAttributeCounts: N ints
    */
    std::array<std::byte, 4> bytes;

    file.read((char*)(bytes.data()), 4);
    int32_t vertexDataCount{ bytesToValue<swapEndian, int32_t>(bytes) };
    std::vector<float> vertexData;
    vertexData.reserve(vertexDataCount);

    file.read((char*)(bytes.data()), 4);
    int32_t vertexIndexCount{ bytesToValue<swapEndian, int32_t>(bytes) };
    std::vector<unsigned int> vertexIndices;
    vertexIndices.reserve(vertexIndexCount);

    file.read((char*)(bytes.data()), 4);
    int32_t vertexAttributeCount{ bytesToValue<swapEndian, int32_t>(bytes) };
    std::vector<int> vertexAttributes;
    vertexIndices.reserve(vertexAttributeCount);

    for (size_t i{ 0 }; i < vertexDataCount; ++i) {
        file.read((char*)(bytes.data()), 4);
        float data{ bytesToValue<swapEndian, float>(bytes) };
        vertexData.push_back(data);
    }

    for (size_t i{ 0 }; i < vertexIndexCount; ++i) {
        file.read((char*)(bytes.data()), 4);
        uint32_t data{ bytesToValue<swapEndian, unsigned int>(bytes) };
        vertexIndices.push_back(data);
    }

    for (size_t i{ 0 }; i < vertexAttributeCount; ++i) {
        file.read((char*)(bytes.data()), 4);
        int32_t data{ bytesToValue<swapEndian, int>(bytes) };
        vertexAttributes.push_back(data);
    }

    Mesh mesh{ vertexData, vertexIndices, vertexAttributes };
}

Mesh::Mesh(const std::filesystem::path& filePath) {
    *this = std::move(fromAssetFile(filePath, UIProperties{}));
}

UIProperties Mesh::assetSaveToMetadata(const std::filesystem::path& path) {
    return UIProperties{};
}

void Mesh::bindVertexArray() const {
    mVAO.bind();
}

size_t Mesh::getIndexCount() const {
    return mIndexCount;
}

Mesh::Mesh(std::span<const float>        vertexData,
           std::span<const unsigned int> vertexIndices,
           std::span<const int>          vertexAttributeCounts) {
    create(vertexData, vertexIndices, vertexAttributeCounts);
}

void Mesh::create(std::span<const float>        vertexData,
                  std::span<const unsigned int> vertexIndices,
                  std::span<const int>          vertexAttributeCounts) {
    mIndexCount = vertexIndices.size();
    mVAO.bind();

    mVBO.bind(GL_ARRAY_BUFFER);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float),
                 vertexData.data(), GL_STATIC_DRAW);

    mIBO.bind(GL_ELEMENT_ARRAY_BUFFER);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 vertexIndices.size() * sizeof(unsigned int),
                 vertexIndices.data(), GL_STATIC_DRAW);

    int floatsPerVertex{ 0 };
    for (int attribCount : vertexAttributeCounts)
        floatsPerVertex += attribCount;
    int bytesPerVertex{ floatsPerVertex * sizeof(float) };

    int currentByteOffset{ 0 };
    for (int i{ 0 }; i < vertexAttributeCounts.size(); ++i) {
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(i, vertexAttributeCounts[i], GL_FLOAT, GL_FALSE,
                              bytesPerVertex,
                              (void*)((intptr_t)currentByteOffset));
        currentByteOffset += vertexAttributeCounts[i] * sizeof(float);
    }
}