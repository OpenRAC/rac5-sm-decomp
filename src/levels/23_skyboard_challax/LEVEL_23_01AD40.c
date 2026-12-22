/* RAC5 role
 * Symbol: func_01AD40
 * Name: FindFirstObjectInSphere
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: high
 * Behavior: Collects candidate objects from two spatial sets with the box
 *   around a sphere, given by a point and a radius. Returns the first one
 *   whose class bit is set in the mask and whose collision shape is hit by the
 *   sphere, or null.
 * Evidence: func_08B4C0 appends candidates to the list at D_001FCC48 for
 *   each of the two sets in D_001FCB78. func_01DB80 tests the shape list
 *   chosen by the last argument, and func_105DE0 tests the box of the object's
 *   record when that list is missing. The two integers passed on to
 *   func_08B4C0 are filters whose bits are not documented.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x01AD40; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x01AD40 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    Vec3 lo;
    float padC;
    Vec3 hi;
    float pad1C;
    float spare[4];
} Query;

typedef struct {
    unsigned char kind;
    char pad01[3];
    int w04;
} Prof;

typedef struct {
    char pad00[0xC];
    Prof *profs[1];
} Slot;

typedef struct {
    char pad00[4];
    Slot *slots;
    char pad08[0x37];
    unsigned char layer;
} Info;

typedef struct {
    char pad00[0x40];
    Info *info;
    unsigned char slot;
} Ent;

typedef struct {
    int w00;
    Ent *ent;
} Ref;

typedef struct {
    char pad00[0x68];
} Cell;

extern Cell D_001FCB78[2];
extern Ref **D_001FCC48;
extern int func_08B4C0(Ref **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern int func_01DB80(Vec3 *pos, float r, int a, int b, Ent *e);
extern int func_105DE0(float r, Vec3 *pos, int a, Ent *e);

static __inline__ Ref **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Ref **list = D_001FCC48;
    Cell *cell = D_001FCB78;

    do {
        list += func_08B4C0(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < D_001FCB78 + 2);
    return list;
}

Ent *func_01AD40(float r, Vec3 *pos, int a, int b, int mask, int index)
{
    Query q;
    Ref **list;
    Ref **base;
    Ref **end;
    Ref **p;
    Cell *cell;
    Ent *e;
    Info *info;
    Slot *s;
    Prof *prof;
    int hit;
    int n;
    int k;
    int w;

    q.lo.x = pos->x - r;
    q.lo.y = pos->y - r;
    q.lo.z = pos->z - r;
    q.hi.x = pos->x + r;
    q.hi.y = pos->y + r;
    q.hi.z = pos->z + r;
    list = Gather(&q.lo, &q.hi, a, b);
    base = D_001FCC48;
    n = list - base;
    p = base;
    end = base + n;
    for (; p != end; p++) {
        e = (*p)->ent;
        info = e->info;
        if (((mask >> info->layer) ^ 1) & 1) {
            continue;
        }
        s = (Slot *)((char *)info->slots + e->slot * 0x34);
        prof = s->profs[index];
        if (prof != 0) {
            hit = func_01DB80(pos, r, prof->w04, prof->kind, e);
        } else {
            hit = func_105DE0(r, pos, *(int *)((char *)s + 0x14), e);
        }
        if (hit != 0) {
            return e;
        }
    }
    return 0;
}
