/* RAC5 role
 * Symbol: func_148C80
 * Name: FindSlotObjectHitByRay
 * Kind: descriptive
 * Subsystem: Collision / Ray query
 * Confidence: high
 * Behavior: Builds the normalized direction and length from the first point
 *   to the second, then tests the twelve entries of the slot table at +0x58 of
 *   the first argument. It skips empty entries and the excluded object, tests
 *   each remaining object against the ray with its model collision record, and
 *   returns the first object hit, or null when none is hit.
 * Evidence: func_01D8C0 is the shape-list ray test, called with the start
 *   point, the direction, the length, the record shape list and count, and the
 *   object. A segment that is almost zero long uses the default direction at
 *   D_001CE2C8. The class that owns the slot table is not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x148C80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x148C80 */
typedef struct Info {
    unsigned char kind;
    char pad[3];
    int val;
} Info;

typedef struct Rec {
    char pad[0x10];
    Info *info;
    char pad2[0x34 - 0x14];
} Rec;

typedef struct Model {
    char pad[4];
    Rec *recs;
} Model;

typedef struct Ent {
    char pad[0x40];
    Model *model;
    unsigned char idx;
} Ent;

typedef struct Slot {
    Ent *e;
    char pad[0x18];
} Slot;

typedef struct World {
    char pad[0x58];
    Slot *slots;
} World;

extern float D_001CE2C8[3];
extern float sqrtf(float x);
extern int func_01D8C0(float *a, float *dir, float len, int v, int k, Ent *e);

Ent *func_148C80(World *w, Ent *skip, float *a, float *b)
{
    float d[3];
    float dir[3];
    float len, len2, inv, r;
    int i;
    Ent *e;
    Info *inf;
    float *def = D_001CE2C8;

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (len2 < 2.3841858e-07f) {
        dir[0] = def[0];
        dir[1] = def[1];
        dir[2] = def[2];
        len = 0.0f;
    } else {
        r = sqrtf(len2);
        inv = 1.0f / r;
        len = r;
        dir[0] = inv * d[0];
        dir[1] = inv * d[1];
        dir[2] = inv * d[2];
    }
    for (i = 0; i < 12; i++) {
        Slot *sl = &w->slots[i];
        e = sl->e;
        if (e == 0 || e == skip)
            continue;
        inf = e->model->recs[e->idx].info;
        if ((unsigned char)func_01D8C0(a, dir, len, inf->val, inf->kind, e))
            return e;
    }
    return 0;
}
