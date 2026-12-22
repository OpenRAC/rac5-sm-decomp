/* RAC5 role
 * Symbol: func_11BB18
 * Name: SweepPointAgainstBox
 * Kind: descriptive
 * Subsystem: Collision / Sweep tests
 * Confidence: high
 * Behavior: Moves a point along a direction and clips the time interval
 *   against the three slabs of an oriented box given by its center, half sizes
 *   and axes. It returns 0 when the interval becomes empty. Otherwise it
 *   stores the entry time and the normal of the slab that was entered last and
 *   returns 1; when the point starts inside, the time is 0 and the normal is
 *   the reversed direction.
 * Evidence: The body projects the offset on each axis, compares the interval
 *   with a tolerance of 0.00001 and has no callee. The accepted caller at
 *   0x11C300 passes the box axes, scaled half sizes and a direction in box
 *   space. The last float of that caller is not read here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11BB18, LEVEL_02.REL + 0x121E60,
 *   LEVEL_03.REL + 0x119D20 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11BB18 */
#define EPS 9.99999974738e-06f

typedef struct Vec3 {
    float x, y, z;
} Vec3;

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_11BB18(float *out_t, Vec3 *out_n, Vec3 *p0, Vec3 *dir, Vec3 *q, Vec3 *rad, Vec3 *n1, Vec3 *n2, Vec3 *n3, float leave, float scale)
{
    Vec3 d;
    float enter;

    d.x = q->x - p0->x;
    d.y = q->y - p0->y;
    d.z = q->z - p0->z;
    enter = 0.0f;
    {
        float speed = dir->x;
        float dist = Dot(&d, n1);
        float lo = dist - rad->x;
        float hi = dist + rad->x;

        if (speed > 0.0f) {
            if (speed * leave < lo - EPS)
                return 0;
            if (speed * enter < lo - EPS) {
                enter = lo / speed;
                out_n->x = -n1->x;
                out_n->y = -n1->y;
                out_n->z = -n1->z;
            }
            if (hi + EPS < speed * enter)
                return 0;
            if (hi + EPS < speed * leave)
                leave = hi / speed;
        } else {
            if (speed * enter < lo - EPS)
                return 0;
            if (speed * leave < lo - EPS)
                leave = lo / speed;
            if (hi + EPS < speed * leave)
                return 0;
            if (hi + EPS < speed * enter) {
                enter = hi / speed;
                out_n->x = n1->x;
                out_n->y = n1->y;
                out_n->z = n1->z;
            }
        }
    }
    {
        float speed = dir->y;
        float dist = Dot(&d, n2);
        float lo = dist - rad->y;
        float hi = dist + rad->y;

        if (speed > 0.0f) {
            if (speed * leave < lo - EPS)
                return 0;
            if (speed * enter < lo - EPS) {
                enter = lo / speed;
                out_n->x = -n2->x;
                out_n->y = -n2->y;
                out_n->z = -n2->z;
            }
            if (hi + EPS < speed * enter)
                return 0;
            if (hi + EPS < speed * leave)
                leave = hi / speed;
        } else {
            if (speed * enter < lo - EPS)
                return 0;
            if (speed * leave < lo - EPS)
                leave = lo / speed;
            if (hi + EPS < speed * leave)
                return 0;
            if (hi + EPS < speed * enter) {
                enter = hi / speed;
                out_n->x = n2->x;
                out_n->y = n2->y;
                out_n->z = n2->z;
            }
        }
    }
    {
        float speed = dir->z;
        float dist = Dot(&d, n3);
        float lo = dist - rad->z;
        float hi = dist + rad->z;

        if (speed > 0.0f) {
            if (speed * leave < lo - EPS)
                return 0;
            if (speed * enter < lo - EPS) {
                enter = lo / speed;
                out_n->x = -n3->x;
                out_n->y = -n3->y;
                out_n->z = -n3->z;
            }
            if (hi + EPS < speed * enter)
                return 0;
        } else {
            if (speed * enter < lo - EPS)
                return 0;
            if (speed * leave < lo - EPS)
                leave = lo / speed;
            if (hi + EPS < speed * leave)
                return 0;
            if (hi + EPS < speed * enter) {
                enter = hi / speed;
                out_n->x = n3->x;
                out_n->y = n3->y;
                out_n->z = n3->z;
            }
        }
    }
    if (enter == 0.0f) {
        out_n->x = -dir->x;
        out_n->y = -dir->y;
        out_n->z = -dir->z;
    }
    *out_t = enter;
    return 1;
}
