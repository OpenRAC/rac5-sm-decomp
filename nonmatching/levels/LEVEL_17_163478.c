/* USA LEVEL_17.REL:0x163478, 268-byte motion update.
 * Pinned GNU EE links 240 bytes with 63 different words from +0x0.
 * Reopen when the lifetime of the retail stack vectors and the
 * position-correction temporaries is understood.
 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Motion {
    char pad00[0x44];
    struct Vec3 velocity;
    float height;
    char pad54[0x60 - 0x54];
    float limit;
};

struct Actor {
    char pad00[0x30];
    struct Vec3 position;
    char pad3c[9];
    unsigned char state;
    char pad46[0x58 - 0x46];
    struct Motion *motion;
};

extern int func_1814A8(struct Actor *);
extern void func_163320(struct Actor *);

void func_163478(struct Actor *actor)
{
    struct Motion *motion = actor->motion;
    struct Vec3 step;
    float correction;

    step.x = motion->velocity.x * 0.033333335f;
    step.y = motion->velocity.y * 0.033333335f;
    step.z = motion->velocity.z * 0.033333335f;
    motion->height -= step.y;
    actor->position.x += step.x;
    actor->position.y += step.y;
    actor->position.z += step.z;
    motion->velocity.y += -0.32666668f;

    if (func_1814A8(actor) == 0 && motion->limit <= motion->height) {
        correction = motion->height - motion->limit;
        actor->state = 2;
        actor->position.y += correction;
        func_163320(actor);
    }
}
