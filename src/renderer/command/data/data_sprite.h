#pragma once

#include "glm/glm.hpp"
#include "vulkan/vulkan.h"
#include <vector>
#include <memory>
#include "renderer/geometry.h"

namespace zidian{
    class Image;
    
    struct DrawSpriteData{
        Rect srcRect;
        Rect dstRect;
        glm::vec4 color;
        glm::mat4 matrix;
        std::shared_ptr<Image> image;

        uint32_t transformMatrixIndex;
        uint8_t flipBits;
    };

    struct SpriteVertex{
        glm::vec3 position;
        glm::vec2 uv;
        glm::vec4 color;
        uint32_t matIndex;
        
        static VkVertexInputBindingDescription bindingDesc();
        static std::vector<VkVertexInputAttributeDescription> attributeDesc();
    };

    struct SpriteUniform{
        static std::array<VkDescriptorSetLayoutBinding, 1> layoutBindingDesc();
    };
}