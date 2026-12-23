/* RAC5 role
 * Symbol: VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3
 * Name: VEC_LookAtUpLeft
 * Kind: recovered
 * Subsystem: Math / Vectors
 * Confidence: high
 * Behavior: Builds two unit vectors perpendicular to a direction. The first
 *   is the level side vector (z, 0, -x), normalized, and the second is the
 *   cross product of the direction and it. When the direction is nearly
 *   vertical it starts from (0, z, -y) as the second vector instead and
 *   derives the first from it. Both results are written through the first two
 *   arguments.
 * Evidence: The boot symbol table names the boot address and its parameter
 *   types; the arithmetic shows the two cross products and the length test
 *   against 2.384185791015625e-07. Which of the two results the callers treat
 *   as left is not checked here.
 * Scope: SCUS_976.15, BOOT 0x01E778F0 and LEVEL_01.REL + 0x127598, one
 *   placement in the boot and one in each of the 20 level modules that hold it
 */

/* Boot routine at 0x01E778F0 and 20 level copies, 560 bytes each.
 */
typedef struct {
    float x, y, z;
} Vec;

extern float sqrtf(float x);

static inline unsigned char Normalize3(Vec *v)
{
    float l = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (l < 2.384185791015625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(l);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

static inline void Copy(Vec *d, Vec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Cross(Vec *r, Vec *a, Vec *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec *u, Vec *v, Vec *n)
{
    Vec a;
    Vec b;
    float inv;
    float l;

    a.x = n->z;
    a.y = 0.0f;
    a.z = -n->x;
    if (Normalize3(&a)) {
        Cross(&b, n, &a);
    } else {
        b.x = 0.0f;
        b.y = n->z;
        b.z = -n->y;
        l = b.x * b.x + b.y * b.y + b.z * b.z;
        inv = 1.0f / sqrtf(l);
        b.x = inv * b.x;
        b.y = inv * b.y;
        b.z = inv * b.z;
        Cross(&a, &b, n);
    }
    Copy(u, &a);
    Copy(v, &b);
}
