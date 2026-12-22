/* RAC5 role
 * Symbol: func_1CF0B0
 * Name: FindSupportBelow
 * Kind: descriptive
 * Subsystem: Actors / Crate stacking
 * Confidence: medium
 * Behavior: Collects the objects between the given object and a point 20
 *   units under it, and keeps the highest one that has a kind listed in
 *   D_00233610, state 1 in the low three flag bits, and exactly the same x and
 *   z position below the object. When its height plus 0.01 is still under the
 *   object, it writes that height plus 1.0 through the second argument and
 *   returns the object found; otherwise it returns 0.
 * Evidence: func_095E10 fills the shared list at D_00238BC8 for the two
 *   regions at D_00238AF8, as in the other region queries of this level. The
 *   exact position test and the added 1.0 fit objects stacked in columns; the
 *   meaning of the five kind values is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1CF0B0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1CF0B0 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Kind {
    char pad00[0x24];
    int id;
} Kind;

typedef struct Obj {
    char pad00[0x30];
    float pos[3];
    char pad3C[4];
    Kind *kind;
    char pad44[0x20];
    unsigned int flags;
} Obj;

typedef struct Node {
    int pad;
    Obj *obj;
} Node;

typedef struct Region {
    char pad00[0x68];
} Region;

extern Region D_00238AF8[2];
extern Node **D_00238BC8;
extern float D_002335C8;
extern int D_00233610[5];

extern int func_095E10(Node **list, Region *region, Vec4 *lo, float *hi, int a, int b);

Obj *func_1CF0B0(Obj *obj, float *height)
{
    Vec4 below[2];
    Vec4 *lo;
    float *pos;
    float x;
    float y;
    float z;
    float best;
    Obj *found;
    Obj *o;
    Node **cursor;
    Node **p;
    Node **end;
    Region *region;
    unsigned int k;
    int count;

    found = 0;
    best = D_002335C8;
    pos = obj->pos;
    x = obj->pos[0];
    z = obj->pos[2];
    lo = below;
    below[0].x = x;
    y = obj->pos[1];
    cursor = D_00238BC8;
    region = D_00238AF8;
    below[0].y = pos[1] - 20.0f;
    below[0].z = pos[2];
    do {
        cursor += func_095E10(cursor, region, lo, pos, 0x29, 1);
        region++;
    } while (region < D_00238AF8 + 2);
    count = cursor - D_00238BC8;
    p = D_00238BC8;
    end = p + count;
    for (; p != end; p++) {
        o = (*p)->obj;
        for (k = 0; k < 5; k++) {
            if (o->kind != 0 && o->kind->id == D_00233610[k]) {
                if ((o->flags & 7) == 1 && o->pos[1] < obj->pos[1] && x == o->pos[0] && z == o->pos[2]
                    && o->pos[1] < y && best < o->pos[1]) {
                    best = o->pos[1];
                    found = o;
                }
                break;
            }
        }
    }
    if (best != D_002335C8) {
        if (best + 0.01f < obj->pos[1]) {
            *height = best + 1.0f;
            return found;
        }
    }
    return 0;
}
