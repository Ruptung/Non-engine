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
    World *world;

    Storage<Transform> *transforms;
    Storage<Physics> *physics;
    Storage<Collider> *colliders;
    KeyFlags *keys;
public:
    PlayerMoveScript(World *world, Entity player, Storage<Transform> *transforms, Storage<Physics> *physics, Storage<Collider> *colliders, KeyFlags *keys)
    :
    world(world),
    transforms(transforms),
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

        if (keys->OnInteract) {
            //printf("wtf");
            MakeBullet({1, 0});
        }
    }


    void MakeBullet(Vector2 target) {
        Transform *player = transforms->Get(thisEntity);

        //Vector2 lookvec = target - player->position;

        Entity bullet = world->CreateEntity();
        world->AddComponent(bullet, Transform(player->position + Vector2{4, 0}, {3,3}));
        world->AddComponent(bullet, Renderable(TILE_ID(1) | TILE_LAYER(2) | TILE_PALETTE(0) | TILE_Y_IVRT));
        world->AddComponent(bullet, Physics());
        world->AddComponent(bullet, Collider());
        world->AddComponent(bullet, Bullet(target, 3));
    }
};
