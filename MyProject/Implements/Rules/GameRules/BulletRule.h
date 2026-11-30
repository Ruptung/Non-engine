#pragma once

#include "Headers/Object.h"
#include "Headers/Storage.h"

#include "Headers/Interfaces/IRule.h"

class BulletRule : public IRule{
private:
    Storage<Physics> &physics;
    Storage<Bullet> &bullets;
public:
    BulletRule(Storage<Physics> &physics,Storage<Bullet> &bullets)
    :
    physics(physics),
    bullets(bullets)
    {}

    void Update() {
        auto &dense_bullets = bullets.All();
        auto &owner_bullets = bullets.Owners();

        for (size_t i=0; i < dense_bullets.size(); i++) {
            Physics *physic = physics.Get(owner_bullets[i]);
            Bullet &bullet = dense_bullets[i];

            physic->Velocity = bullet.vector;
        }
    }
private:
};
