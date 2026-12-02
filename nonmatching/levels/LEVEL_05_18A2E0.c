/*
 * LEVEL_05.REL [0x18A2E0, 0x18A470).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 308 of 400 bytes with 100 differing words. First
 * difference +0x0.
 * Reopen after explaining the stack vector stores with no live consumer in the measured
 * call contract. This attempt retains the observable setup operations.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0x64];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned int first;
    unsigned int second;
    unsigned char mode;
} Links;

typedef struct {
    unsigned char reserved_00[0x14];
    void *parameter;
    float rate;
    int owner;
} Effect;

typedef struct {
    unsigned char reserved_00[0x24];
    float speed;
} EffectParams;

typedef struct {
    Effect effects[3];
    int counter;
    unsigned char slot;
} Work;

typedef struct Actor {
    unsigned char reserved_00[0x20];
    Vec3 orientation;
    unsigned char reserved_2C[4];
    Vec3 position;
    unsigned char reserved_3C[0x18];
    Links *links;
    Work *work;
} Actor;

extern unsigned char *D_001F5E14;
extern void *D_001F7824;
extern EffectParams D_001F7828;
extern void *D_001F785C;
extern EffectParams D_001F7860;
extern void *D_001F7894;
extern EffectParams D_001F7898;

extern void func_18AA48(Actor *, unsigned char);
extern unsigned char func_1627D0(char *, Owner *, unsigned char, Vec3 *, Vec3 *, int, int);
extern void func_106E98(Effect *, void *, EffectParams *, void *);
extern unsigned char func_0263C0(unsigned int);

static __inline__ void rebase_live_actor(unsigned int *slot)
{
    unsigned char *target;

    if (*slot != 0) {
        target = D_001F5E14 + *slot;
        if (*(unsigned int *)(target + 0x40) != 0)
            *slot = (unsigned int)target;
        else
            *slot = 0;
    }
}

int func_18A2E0(Actor *actor)
{
    Links *links = actor->links;
    Work *work = actor->work;

    rebase_live_actor(&links->first);
    rebase_live_actor(&links->second);
    if (links->second != 0) {
        work->slot = func_1627D0((char *)links->second, (Owner *)actor, 0,
                               &actor->position, &actor->orientation, (int)func_18AA48, 0);
    } else {
        work->slot = 0xFF;
    }

    func_106E98(&work->effects[0], D_001F7824, &D_001F7828, actor);
    func_106E98(&work->effects[1], D_001F785C, &D_001F7860, actor);
    func_106E98(&work->effects[2], D_001F7894, &D_001F7898, actor);
    work->counter = 0;
    if (links->mode != 0 && func_0263C0(6) != 0)
        return -1;
    return 1;
}
