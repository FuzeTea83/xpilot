#include "Player.hpp"

#include "Bullet.hpp"

void Player::resolveAllEntityCollision()
{
    const std::vector<Entity *> &entities = getWorld().getEntities();

    for (auto it = entities.begin(); it != entities.end() && !dead; ++it)
    {
        Entity *entity = *it;
        if (entity->getId() == getId()) { continue; }

        switch (entity->getType())
        {
            case EntityType::Player:
            {
                const auto otherPlayer = dynamic_cast<Player *>(entity);
                if (otherPlayer != nullptr) { resolvePlayerCollision(*otherPlayer); }
                break;
            }
            case EntityType::Bullet:
            {
                const auto bullet = dynamic_cast<const Bullet *>(entity);
                if (bullet != nullptr && bullet->ownerId != getId() && isCollidingEntity(*bullet)) { dead = true; }
                break;
            }
        }
    }
}

void Player::resolvePlayerCollision(Player &player)
{
    glm::dvec2 delta = player.position - position;
    const double distanceSquared = glm::dot(delta, delta);
    const double radiusSum = getRadius() + player.getRadius();

    if (distanceSquared >= radiusSum * radiusSum) return;

    double distance = glm::sqrt(distanceSquared);

    if (distance == 0)
    {
        delta = glm::dvec2(1, 0);
        distance = 1;
    }

    const glm::dvec2 normal = delta / distance;
    const double penetration = radiusSum - distance;

    position -= normal * penetration * 0.5;
    player.position += normal * penetration * 0.5;
}

bool Player::isCollidingEntity(const Entity &other) const
{
    const glm::dvec2 delta = position - other.position;
    const double combinedSize = getRadius() + other.getRadius();
    return glm::dot(delta, delta) <= combinedSize * combinedSize;
}
