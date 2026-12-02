/* USA LEVEL_01.REL:0x07D230, 788-byte candidate.
 * Pinned GNU EE tools at -O2 -G0 link 800 bytes at 15 reviewed placements.
 * First differing word +0x10 in Level 01. The initial area traversal and
 * actor setup loop have different register lifetimes and branch scheduling.
 * Retry with independently confirmed class callback producers and layouts.
 */
typedef struct Area Area;
typedef struct Actor Actor;

typedef struct {
    char unknown[0x58];
    void (*before_setup)(Area *);
    void (*after_setup)(Area *);
} AreaClass;

struct Area {
    char unknown_00[0x10];
    AreaClass *type;
    char unknown_14[0x30];
};

typedef struct {
    char unknown_00[0x14];
    int (*initialize)(Actor *);
    char unknown_18[0x28];
    unsigned short active_count;
} ActorClass;

struct Actor {
    float basis[4][4];
    ActorClass *type;
    char unknown_44[0x18];
    unsigned int enabled;
    unsigned int handle;
    unsigned int flags;
    char unknown_68[0x18];
};

typedef struct {
    char unknown_00[0x34];
    Area *areas;
    int area_count;
    char unknown_3c[8];
    Actor *actors;
    int actor_count;
} SetupRecords;

extern SetupRecords *D_00206D90;
extern int D_0023A88C;
extern int D_0023AB90;
extern int D_0023AD18;
extern int D_001F615C;

extern void func_07D1C8(char *area);
extern int func_019478(int actor_address);
extern int func_07D160(Actor *);
extern void func_080CD8(Actor *);

static __inline__ float length_squared(const float *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

void func_07D230(void)
{
    Area *area = D_00206D90->areas;
    Area *area_end = area + D_00206D90->area_count;
    Actor *actor;
    Actor *actor_end;

    for (; area != area_end; area++) {
        if (area->type->before_setup)
            area->type->before_setup(area);
        func_07D1C8((char *)area);
    }

    D_0023A88C = 0;
    D_0023AB90 = 0;
    D_0023AD18 = 0;
    D_001F615C = 0;
    actor = D_00206D90->actors;
    actor_end = actor + D_00206D90->actor_count;
    for (; actor < actor_end; actor++) {
        if (actor->flags & 1) {
            if (actor->type)
                D_001F615C++;
            else
                actor->flags &= ~1U;
        }
    }

    actor = D_00206D90->actors;
    actor_end = actor + D_00206D90->actor_count;
    for (; actor < actor_end; actor++) {
        if (actor->enabled && actor->type) {
            if (!func_019478((int)actor) && func_07D160(actor)) {
                func_080CD8(actor);
                if (actor->type->initialize(actor) == 1) {
                    float lengths[3];
                    const float *largest;

                    lengths[0] = length_squared(actor->basis[1]);
                    lengths[1] = length_squared(actor->basis[2]);
                    lengths[2] = length_squared(actor->basis[0]);
                    largest = lengths[1] < lengths[0] ? &lengths[0] : &lengths[1];
                    largest = lengths[2] < *largest ? largest : &lengths[2];
                    if (1.2f < *largest || *largest < 0.8f)
                        actor->flags |= 0x800000U;
                    continue;
                }
            }
            if ((actor->flags & 1) && actor->type)
                actor->type->active_count--;
            actor->flags &= ~1U;
            D_001F615C--;
        }
    }

    area = D_00206D90->areas;
    area_end = area + D_00206D90->area_count;
    for (; area != area_end; area++) {
        if (area->type->after_setup)
            area->type->after_setup(area);
    }
}
