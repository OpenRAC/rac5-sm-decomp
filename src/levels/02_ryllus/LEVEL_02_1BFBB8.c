/* RAC5 role
 * Symbol: func_1BFBB8
 * Name: QueryPathIgnoringSelf
 * Kind: inferred
 * Subsystem: Collision / Path query
 * Confidence: medium
 * Behavior: Builds a start point half a unit above the given position and an
 *   end point at height zero, then calls func_027530 with both points and a
 *   radius. While the query runs it sets flag 8 in the object's own record of
 *   the D_00246BF8 tables, and clears it again afterwards. It returns the
 *   result of the query.
 * Evidence: The record is found from the class and index halves of the
 *   object's id at 0x44, and an id of 0xFFFF skips the flag. That flag 8 hides
 *   the object from the query is an inference from setting it only around the
 *   call.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BFBB8; one complete USA placement
 */

/* LEVEL_02.REL:0x1BFBB8 */
typedef struct Ent {
    char pad0[8];
    unsigned short flags;
    char padA[6];
} Ent;
typedef struct Cls {
    char pad0[0x64];
    Ent *ents;
} Cls;
typedef struct Id {
    unsigned short id;
    char pad2;
    unsigned char cls;
} Id;
typedef struct S {
    char pad0[0x44];
    Id idc;
} S;
typedef struct O {
    char pad0[0x58];
    S *s;
} O;
extern Cls D_00246BF8[];
extern int func_027530(float *a, float *b, float radius);

int func_1BFBB8(O *o, float *p, float *q, float radius)
{
    float a[3];
    float b[3];
    S *s;
    Id *t;
    int r;
    Ent *e;
    float height;

    height = p[1] + 0.5f;
    a[0] = p[0];
    a[2] = p[2];
    a[1] = height;
    b[0] = q[0];
    b[1] = 0.0f;
    b[2] = q[1];
    s = o->s;
    t = &s->idc;
    if (s->idc.id != 0xFFFF) {
        e = D_00246BF8[t->cls].ents + s->idc.id;
        e->flags |= 8;
    }
    r = func_027530(a, b, radius);
    if (s->idc.id != 0xFFFF) {
        e = D_00246BF8[t->cls].ents + s->idc.id;
        e->flags &= ~8;
    }
    return r;
}
