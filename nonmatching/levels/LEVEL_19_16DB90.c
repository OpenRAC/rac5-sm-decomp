/*
 * pinned links 248/268 bytes, 63 different words, first byte +0x0.
 * Recover the original position and displacement temporary lifetimes. The
 * scalarized source omits materialized vector stores.
 */
/* Update the actor's position and select state 2 at the subrecord threshold. */
struct Vec3 {
    float x, y, z;
};

struct Motion {
    char pad00[0x44];
    struct Vec3 velocity;
    float displacement;
    char pad54[0x0c];
    float threshold;
};

struct Actor {
    char pad00[0x30];
    struct Vec3 position;
    char pad3c[9];
    unsigned char state;
    char pad46[0x12];
    struct Motion *motion;
};

extern int func_18CEC8(struct Actor *actor);
extern void func_16DA38(struct Actor *actor);

void func_16DB90(struct Actor *actor)
{
    struct Motion *motion = actor->motion;
    const float step = 0.03333333507180214f;
    struct Vec3 delta;

    delta.x = motion->velocity.x * step;
    delta.y = motion->velocity.y * step;
    delta.z = motion->velocity.z * step;

    motion->displacement -= delta.y;
    actor->position.x += delta.x;
    actor->position.y += delta.y;
    actor->position.z += delta.z;
    motion->velocity.y += -0.3266666829586029f;

    if (func_18CEC8(actor) != 0)
        return;
    if (motion->threshold <= motion->displacement) {
        actor->state = 2;
        actor->position.y += motion->displacement - motion->threshold;
        func_16DA38(actor);
    }
}
