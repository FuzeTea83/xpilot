#ifndef XPILOT_CORE_WORLD_HPP
#define XPILOT_CORE_WORLD_HPP

#include <cstdint>
#include <vector>

#define CHUNK_SIZE 32
#define WORLD_SIZE_IN_CHUNKS 128
#define CHUNK_COUNT (WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS)
#define WORLD_SIZE (CHUNK_SIZE * WORLD_SIZE_IN_CHUNKS)
#define OBSTACLE_COUNT 5000000
#define OBSTACLE_SIZE 1

struct Obstacle
{
    uint16_t x;
    uint16_t y;
};

using Chunk = std::vector<Obstacle>;

class GameObject;

class World
{
    const long _seed;
    Chunk *_chunks = nullptr;
    std::vector<GameObject *> _gameObjects;

    void generateObstacles() const;

public:
    explicit World(long seed);

    ~World();

    std::vector<GameObject *> getGameObjects() const;

    World(const World &) = delete;

    World &operator=(const World &) = delete;

    World(World &&other) noexcept;

    World &operator=(World &&other) noexcept;

    long getSeed() const;

    const Chunk &getChunk(uint16_t x, uint16_t y) const;

    const Chunk &getChunk(double x, double y) const;
};

#endif //XPILOT_CORE_WORLD_HPP
