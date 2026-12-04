#pragma once

#include "glm/glm.hpp"
#include "glm/gtc/constants.hpp"

namespace zidian {
    using Color3f = glm::vec3;
    using Color4f = glm::vec4;

    inline constexpr float PI = glm::pi<float>();
    inline constexpr float TWO_PI = glm::two_pi<float>();
    inline constexpr float HALF_PI = glm::half_pi<float>();
}