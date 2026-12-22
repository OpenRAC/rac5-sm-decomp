/* RAC5 role
 * Symbol: func_01C818
 * Name: FindNearestObjectInRadius
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: high
 * Behavior: Collects candidate objects from two spatial sets with the box
 *   around a sphere, given by a point and a radius. Returns the one whose
 *   position is nearest to the point and closer than the radius, among those
 *   whose class bit is set in the mask, or null.
 * Evidence: func_0921F8 appends candidates to the list at D_00216F48 for
 *   each of the two sets in D_00216E78. The class number is the byte at +0x3F
 *   of the object's class record and the position is at +0x30. The two
 *   integers passed on to func_0921F8 are filters whose bits are not
 *   documented. The callers pass a fifth integer argument that this function
 *   does not read.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x01BC08; 12 complete USA placements
 *   share this behavior
 */

/* USA LEVEL_09.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_01C818.c
   (LEVEL_01.REL 0x01C818, matched in PR #477), placed at 0x01BC08. Calls and data
   use this module's local addresses. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x3F];
    unsigned char cat;
} Kind;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Kind *kind;
} Obj;

typedef struct {
    int pad;
    Obj *obj;
} Rec;

typedef struct {
    char pad[0x68];
} Entry;

typedef struct {
    float mn[4];
    float mx[4];
    float spare[4];
} Box;

extern Entry D_00216E78[2];
extern Rec **D_00216F48;
extern int func_0921F8(Rec **dst, Entry *e, float *mn, float *mx, int a, int b);

static __inline__ Rec **Gather(float *lo, float *hi, int a, int b)
{
    Rec **cur = D_00216F48;
    Entry *e = D_00216E78;

    do {
        cur += func_0921F8(cur, e, lo, hi, a, b);
        e++;
    } while (e < D_00216E78 + 2);
    return cur;
}

Obj *func_01C818(float *c, int a, int b, int mask, int unusedFlag, float r)
{
    Box box;
    Entry *e;
    Rec **cur;
    Rec **p;
    Rec **end;
    Rec **list;
    int n;
    Obj *best;
    Obj *o;
    Vec3 *q;
    float best2;
    float d2;
    float dx;
    float dy;
    float dz;

    best = 0;
    best2 = r * r;
    box.mn[0] = c[0] - r;
    box.mn[1] = c[1] - r;
    box.mn[2] = c[2] - r;
    box.mx[0] = c[0] + r;
    box.mx[1] = c[1] + r;
    box.mx[2] = c[2] + r;
    cur = Gather(box.mn, box.mx, a, b);
    list = D_00216F48;
    n = cur - list;
    p = list;
    end = list + n;
    if (p != end) {
        do {
            o = (*p)->obj;
            p++;
            if ((((mask >> o->kind->cat) ^ 1) & 1) == 0) {
                q = &o->pos;
                dx = q->x - c[0];
                dy = q->y - c[1];
                dz = q->z - c[2];
                d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < best2) {
                    best = o;
                    best2 = d2;
                }
            }
        } while (p != end);
    }
    return best;
}
