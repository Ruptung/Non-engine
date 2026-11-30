#pragma once

#include "Headers/World.h"
#include "Headers/Interfaces/IRule.h"

class CreatureRule : public IRule {
private:
    World *world;
    Storage<Creature> &creatures;

public:
    CreatureRule(World *world, Storage<Creature> &creatures)
    : world(world),
    creatures(creatures)
    {
    }

    void Update() override {
        auto &owner_creatures = creatures.Owners();

        for (size_t i = 0; i < owner_creatures.size(); i++) {
            Creature &creature = creatures.All()[i];

            creature.Health += creature.HealthDelta;
            if (creature.Health <= 0) {
                world->DestroyEntity(owner_creatures[i]);
            }

            creature.HealthDelta = 0;
        }
    }
};
