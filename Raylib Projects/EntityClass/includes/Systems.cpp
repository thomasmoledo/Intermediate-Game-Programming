#include "Systems.h"
#include <cmath>

void movementSystem(Registry &reg, float dt)
{
    for (auto &[e, m] : reg.movements)
    {
        auto iter = reg.transforms.find(e);
        if (iter == reg.transforms.end()) continue;

        iter->second.position.x += m.speed * m.direction.x * dt;
        iter->second.position.y += m.speed * m.direction.y * dt;
    }
}

void animationSystem(Registry &reg, float dt)
{
    for (auto &[e, anim] : reg.animations)
    {
        // Get the sprite and movement components for this entity
        auto sIter = reg.sprites.find(e);
        auto mIter = reg.movements.find(e);
        if (sIter == reg.sprites.end() || mIter == reg.movements.end()) continue;
        const Sprite &spt = sIter->second;
        const Movement &mov = mIter->second;

        // Only animate if the sprite has an atlas and the entity is moving
        if (spt.type != ATLAS) continue;
        if (GetLength(mov.direction) == 0.0f) continue;

        // Choose the direction
        const auto &frames = anim.atlas.at(mov.facing);
        if (frames.empty()) continue;

        // Update the current frame if enough time has passed
        anim.time += dt;
        if (anim.time >= 1.0f / anim.frameSpeed)
        {
            anim.time = 0.0f;
            anim.currentFrame = (anim.currentFrame + 1) % static_cast<int>(frames.size());
        }
    }
}

void renderSystem(Registry &reg)
{
    for (auto &[e, sprite] : reg.sprites)
    {
        // Get the transform component for this entity
        auto tIter = reg.transforms.find(e);
        if (tIter == reg.transforms.end()) continue;
        const Transform2D &t = tIter->second;
        
        Rectangle src;

        // If sprite has an atlas, get the UV rectangle for the current frame
        if (sprite.type == ATLAS)
        {
            // Get the animation and movement components for this entity
            auto aIter = reg.animations.find(e);
            auto mIter = reg.movements.find(e);
            if (aIter == reg.animations.end() || mIter == reg.movements.end()) continue;
            const Movement &mov = mIter->second;
            const Animation &anim = aIter->second;

            // Get the texture coordinates from the current frame and direction
            int frame = anim.atlas.at(mov.facing)[anim.currentFrame];
            src = getUVRectangle(&sprite.texture, frame,
                                 sprite.sheetDimensions.y, sprite.sheetDimensions.x);
        }

        // If sprite is a single texture, use the whole texture
        else
        {
            src = { 0.0f, 0.0f,
                    static_cast<float>(sprite.texture.width),
                    static_cast<float>(sprite.texture.height) };
        }

        // Draw the sprite
        Rectangle dst    = { t.position.x, t.position.y, t.scale.x, t.scale.y };
        Vector2   origin = { t.scale.x / 2.0f, t.scale.y / 2.0f };
        DrawTexturePro(sprite.texture, src, dst, origin, t.angle, WHITE);
    }
}

bool isColliding(const Registry &reg, Entity a, Entity b)
{
    const Transform2D &ta = reg.transforms.at(a);
    const Transform2D &tb = reg.transforms.at(b);
    const Collider  &ca = reg.colliders.at(a);
    const Collider  &cb = reg.colliders.at(b);

    float xDistance = std::fabs(ta.position.x - tb.position.x)
                      - (ca.dimensions.x + cb.dimensions.x) / 2.0f;
    float yDistance = std::fabs(ta.position.y - tb.position.y)
                      - (ca.dimensions.y + cb.dimensions.y) / 2.0f;

    return xDistance < 0.0f && yDistance < 0.0f;
}