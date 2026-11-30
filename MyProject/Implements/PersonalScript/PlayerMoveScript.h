#pragma once

#include "Headers/Interfaces/IScript.h"
#include "Headers/Storage.h"
#include "Headers/Object.h"
#include "Headers/Addons/Tile_Addon/TileSystem.h"

#include "Implements/EventListeners/BasicKeyTest.h"

enum WorldFlag : uint16_t {
    FLAG_NONE       = 0,
    FLAG_SOLID      = 1 << 0,
    // WIP ...
};

class PlayerMoveScript : public IScript {
private:
    Storage<Transform> *transforms;
    Storage<Physics> *physics;
    Storage<Collider> *colliders;
    KeyFlags *keys;
public:
    PlayerMoveScript(Entity player, Storage<Transform> *transforms, Storage<Physics> *physics, Storage<Collider> *colliders, KeyFlags *keys)
    : transforms(transforms),
    physics(physics),
    colliders(colliders),
    keys(keys)
    {
        thisEntity = player;
    }


    void Start() override {

    }

    void Update() override {
        physics->Get(thisEntity)->Velocity = static_cast<Vector2>(keys->axis).normalize() * 0.8f;

        if (keys->interact) {
            Entity e = ColliderRule::RayCastAxis(*colliders, *transforms, *transforms->Get(thisEntity), {-1, 0});

            if (!(e == NO_ENTITY)) {
                printf("raycast!\n");
            }
        }
    }
};
