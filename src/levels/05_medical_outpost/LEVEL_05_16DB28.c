/* RAC5 role
 * Symbol: func_16DB28
 * Name: ClaimNearbyObjects
 * Kind: inferred
 * Subsystem: Actors / Object pickup
 * Confidence: medium
 * Behavior: Does nothing when func_16D9B8 reports no free slot. Otherwise it
 *   looks up the object group of each of six keys and passes every active
 *   object closer than two units to the actor to func_16D9F0, and stops as
 *   soon as the value returned by func_16D9B8 has been counted down to zero.
 * Evidence: func_16D9F0 claims a free slot of the actor and starts an effect
 *   on the object. func_16D9B8 returns only 0 or 1, so at most one object is
 *   handled per call. D_0020F6D8 holds the six group keys and D_001F5E10 the
 *   group table; which classes the keys name is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16DB28; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x16DB28 */
typedef struct Vec3 Vec3;
typedef struct Elem Elem;
typedef struct Group Group;
typedef struct Table Table;
typedef struct Actor Actor;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Elem {
    char pad0[0x30];
    Vec3 pos;
    char pad3C[0x64 - 0x3C];
    unsigned int flags;
    char pad68[0x80 - 0x68];
};

struct Group {
    char pad0[0xC];
    Elem *elems;
    char pad1[0x24 - 0x10];
    unsigned int key;
    char pad2[0x30 - 0x28];
    unsigned int count;
    char pad3[0x44 - 0x34];
};

struct Table {
    char pad0[0x34];
    Group *groups;
    unsigned int count;
};

struct Actor {
    char pad0[0x30];
    Vec3 pos;
};

static inline float Dist2(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

extern Table *D_001F5E10;
extern unsigned int D_0020F6D8[6];
extern int func_16D9B8(Actor *actor);
extern void func_16D9F0(Actor *actor, Elem *elem);

static inline Group *FindGroup(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10->count; i++) {
        if (D_001F5E10->groups[i].key == key) {
            return &D_001F5E10->groups[i];
        }
    }
    return 0;
}

void func_16DB28(Actor *actor)
{
    int left;
    unsigned int k;
    Group *g;
    Elem *e;
    Elem *end;
    Elem *elems;

    left = func_16D9B8(actor);
    if (left == 0) {
        return;
    }
    for (k = 0; k < 6; k++) {
        g = FindGroup(D_0020F6D8[k]);
        if (g != 0) {
            elems = g->elems;
            end = elems + g->count;
            for (e = elems; e != end; e++) {
                if (e->flags & 1) {
                    if (Dist2(&e->pos, &actor->pos) < 4.0f) {
                        func_16D9F0(actor, e);
                        left--;
                        if (left == 0) {
                            return;
                        }
                    }
                }
            }
        }
    }
}
