/* LEVEL_10:0x1CDF78 -- state handler of an object with a linked record: state 1 runs the record's step and, when it succeeds, finishes it and clears the state; state 2 runs the record's second step. */
struct Actor;
struct Point;

struct AttackPreset {
    float progressStep;
    float angleStep;
    int (*onHit)(struct Actor *actor, struct Actor *target, struct Point *point);
};

struct AttackState {
    char pad00[0xCC];
    struct Actor *hitbox;
};

struct Actor {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    struct AttackState *attack;
};

extern const struct AttackPreset D_00233530;

extern int func_12E058(struct AttackState *r, struct Actor *o,
                       struct Actor *hitbox, const struct AttackPreset *preset);
extern void func_12DEB8(void *sub);
extern void func_12D298(char *a0, struct Actor *o, struct Actor *hitbox, int a3, int t0);

void func_1CDF78(struct Actor *o)
{
    struct AttackState *r = o->attack;

    switch (o->state) {
    case 1:
        if (func_12E058(r, o, r->hitbox, &D_00233530) != 0) {
            func_12DEB8(r);
            o->state = 0;
        }
        break;
    case 2:
        func_12D298((char *)r + 0xC4, o, r->hitbox, 0, 0);
        break;
    }
}
