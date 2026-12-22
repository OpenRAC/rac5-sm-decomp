/* RAC5 role
 * Symbol: func_13F898
 * Name: UpdateViewOffsetAndAngle
 * Kind: descriptive
 * Subsystem: Vector math / Offsets
 * Confidence: medium
 * Behavior: Subtracts the position of the target object from a point and
 *   from the stored anchor, and stores twice the anchor difference in the
 *   object. It then stores the angle atan2f(k, 0.5) and the length sqrtf(k*k +
 *   0.25) for the scalar argument k. The difference to the point argument is
 *   computed into a local vector that is not used afterwards.
 * Evidence: The target pointer is the first field and its position is read
 *   at 0x30. The named imports atan2f and sqrtf give the angle and length
 *   written at 0x28 and 0x2C; the purpose of the resulting pair is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x13F898, LEVEL_02.REL + 0x145C10,
 *   LEVEL_03.REL + 0x13DCA8 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x13F898 */
struct V3 {
    float x;
    float y;
    float z;
};
struct T {
    char pad[0x30];
    struct V3 pos;
};
struct AL {
    float ang;
    float len;
};
struct O {
    struct T *t;
    char pad4[0xC];
    struct V3 a;
    char pad1c[0xC];
    struct AL al;
    struct V3 pos;
};
extern float atan2f(float y, float x);
extern float sqrtf(float x);

void func_13F898(struct O *o, struct V3 *p, float k)
{
    struct V3 d;
    struct T *t = o->t;
    struct V3 *tp = &t->pos;
    struct V3 *ap = &o->a;
    struct V3 *op = &o->pos;
    struct AL *al = &o->al;
    d.x = p->x - tp->x;
    d.y = p->y - tp->y;
    d.z = p->z - tp->z;
    op->x = ap->x - tp->x;
    op->y = ap->y - tp->y;
    op->z = ap->z - tp->z;
    op->x = op->x + op->x;
    op->y = op->y + op->y;
    op->z = op->z + op->z;
    al->ang = atan2f(k, 0.5f);
    al->len = sqrtf(k * k + 0.25f);
}
