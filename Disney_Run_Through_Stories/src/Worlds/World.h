#ifndef WORLD_H
#define WORLD_H

#include "../Engine/Lighting.h"
#include <string>
#include <glm/glm.hpp>

struct DisneyWorldDef {
    int id;
    std::string title;
    std::string hero;
    std::string villain;
    std::string ability;
    std::string collectible;
    std::string environmentDescription;
    std::string movieQuote;
    std::string villainQuote;
    std::string storyObjective;
    glm::vec4 roadColor;
    glm::vec4 borderColor;
    WorldLighting lighting;
};

#endif // WORLD_H
