/* RAC5 role
 * Symbol: func_136348
 * Name: GetObjectBounds
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: medium
 * Behavior: Computes the bounding box of the current collision part of an
 *   object with func_074C20, moves both corners by the object position and
 *   lowers the first corner by half a unit. Returns 0 when the object has no
 *   such part, otherwise 1.
 * Evidence: func_074C20 writes the two corners relative to the object and
 *   returns whether it found a shape. The position is at 0x30. Why the lower
 *   corner gets the extra half unit is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x136348; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x136348 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Obj;

extern int func_074C20(Vec3 *a, Vec3 *b, Obj *o);

int func_136348(Vec3 *a, Vec3 *b, Obj *o)
{
    Vec3 *p;

    if (func_074C20(a, b, o) == 0)
        return 0;
    p = &o->pos;
    a->x = a->x + p->x;
    a->y = a->y + p->y;
    a->z = a->z + p->z;
    b->x = b->x + p->x;
    b->y = b->y + p->y;
    b->z = b->z + p->z;
    a->y = a->y - 0.5f;
    return 1;
}
