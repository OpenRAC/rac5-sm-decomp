/* LEVEL_10.REL [0x1CE328, 0x1CE3C0), USA.
 * The pinned GNU EE divpad route links all 152 bytes in isolation.
 * Review the typed owner-slot installer and the packed sweep callback
 * before checking this body in the complete module.
 */
struct Actor {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct AttackState *attack;
};

struct AttackState {
    char pad00[0xCC];
    struct Actor *hitbox;
};

struct Point {
    float x, y, z;
};

struct AttackPreset {
    float progressStep;
    float angleStep;
    int (*onHit)(struct Actor *actor, struct Actor *target, struct Point *point);
};

extern const struct AttackPreset D_00233530;
extern float func_12EAF0(struct AttackState *attack, struct Point *points,
                        struct Actor *actor);
extern void func_1AAB10(struct Actor *hitbox, int mask, unsigned int bits);
extern void func_12E608(struct AttackState *attack, struct Actor *actor,
                        struct Actor *hitbox, struct Point *points,
                        unsigned int count, const struct AttackPreset *preset,
                        float radius);

void func_1CE328(struct Actor *actor)
{
    struct Point points[4];
    struct AttackState *attack = actor->attack;
    float radius = func_12EAF0(attack, points, actor);

    if (actor->state == 2) {
        func_1AAB10(attack->hitbox, -1, 8);
        func_12E608(attack, actor, attack->hitbox, points, 4,
                    &D_00233530, radius);
        func_1AAB10(attack->hitbox, ~8, 0);
    }
}
