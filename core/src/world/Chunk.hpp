#ifndef XPILOT_CORE_CHUNK_HPP
#define XPILOT_CORE_CHUNK_HPP

#include <glm/glm.hpp>
#include "Obstacle.hpp"

struct Chunk
{
    glm::u16vec2 position;
    std::vector<Obstacle> obstacles;

    bool operator<(const Chunk &o) const
    {
        return position.x < o.position.x || (position.x == o.position.x && position.y < o.position.y);
    }
};


#endif //XPILOT_CORE_CHUNK_HPP
