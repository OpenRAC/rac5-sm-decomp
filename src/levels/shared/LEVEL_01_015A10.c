/* RAC5 role
 * Symbol: func_015A10
 * Name: PickCornerDetourPoint
 * Kind: descriptive
 * Subsystem: Math / Steering
 * Confidence: medium
 * Behavior: Finds a 2D point that leads a path from one point to another
 *   around a rectangle, given by its centre, two direction vectors and two
 *   half sizes. If the goal is already beyond the near edge, the goal itself
 *   is returned. If it lies beyond one of the two side edges, the corner on
 *   that side is returned. Otherwise it returns the corner with the shorter
 *   total path, measured from the start to the near corner plus from the goal
 *   to the far corner.
 * Evidence: The far corners are the near ones moved by minus two times the
 *   first half size. The rectangle reading follows from the arithmetic. Which
 *   movement code calls the routine is still unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x015A10, LEVEL_02.REL + 0x0165D8,
 *   LEVEL_03.REL + 0x0159F8 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x015A10 */
typedef struct {
    float x;
    float y;
} Vec2;

extern float sqrtf(float x);

static __inline__ float Dot2(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ void AddScaled2(Vec2 *d, const Vec2 *a, const Vec2 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
}

static __inline__ void Add2(Vec2 *d, const Vec2 *a, const Vec2 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
}

static __inline__ void Scale2(Vec2 *d, const Vec2 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
}

static __inline__ void Copy2(Vec2 *d, const Vec2 *a)
{
    d->x = a->x;
    d->y = a->y;
}

static __inline__ float Dist2(const Vec2 *a, const Vec2 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float len2 = dx * dx + dy * dy;

    return sqrtf(len2);
}

void func_015A10(Vec2 *out, Vec2 *p, Vec2 *q, Vec2 *c, Vec2 *da, Vec2 *db, float t, float s)
{
    Vec2 c1;
    Vec2 c2;
    Vec2 c3;
    Vec2 d;
    Vec2 e2;
    Vec2 e3;
    float along;
    float l2;
    float l3;

    AddScaled2(&c1, c, da, t);
    along = Dot2(da, &c1);
    if (along <= Dot2(da, q)) {
        Copy2(out, q);
        return;
    }
    AddScaled2(&c2, &c1, db, s);
    along = Dot2(db, &c2);
    if (along <= Dot2(db, q)) {
        Copy2(out, &c2);
        return;
    }
    AddScaled2(&c3, &c1, db, -s);
    along = Dot2(db, &c3);
    if (along >= Dot2(db, q)) {
        Copy2(out, &c3);
        return;
    }
    Scale2(&d, da, t * -2.0f);
    Add2(&e2, &c2, &d);
    l2 = Dist2(p, &c2) + Dist2(q, &e2);
    Add2(&e3, &c3, &d);
    l3 = Dist2(p, &c3) + Dist2(q, &e3);
    if (l2 < l3)
        Copy2(out, &c2);
    else
        Copy2(out, &c3);
}
