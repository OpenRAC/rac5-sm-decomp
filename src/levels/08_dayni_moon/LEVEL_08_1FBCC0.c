/* RAC5 role
 * Symbol: func_1FBCC0
 * Name: ResolveBodyCollision
 * Kind: descriptive
 * Subsystem: Physics / Body contacts
 * Confidence: high
 * Behavior: Resolves the contact of two bodies in the horizontal plane. It
 *   takes the part of each body's speed along the contact normal and works out
 *   from the two masses the velocity change of a bouncy contact, then moves
 *   both bodies apart along the push direction by the given depth, shared by
 *   speed times mass, or by mass alone when both are nearly at rest. Both
 *   colliders' callbacks receive their velocity change and the hit point. When
 *   either speed is at least 0.0667 it plays the positional sound D_00252844
 *   at the hit point, at the height of the first body.
 * Evidence: The mass at collider + 0x10 enters the two-body formula with
 *   factors 1.5 and 0.5, and SND_PlayPositionalSound is a named import. The
 *   names speed, direction and radius are read from how the two motion records
 *   are used here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1FBCC0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1FBCC0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Body;

typedef struct {
    int w00;
    void (*hit)(Body *self, Body *other, Vec2 *impulse, Vec2 *point, int first);
    char pad08[8];
    float mass;
} Collider;

typedef struct {
    Body *body;
    Collider *collider;
} Entry;

typedef struct {
    float w00;
    float w04;
    Vec2 dir;
    float speed;
    float radius;
} Motion;

extern struct GDE_Sound *D_00252844;
extern unsigned int D_0023CB38;
extern float fabsf(float x);
extern int SND_PlayPositionalSound(struct GDE_Sound *sound, const Vec3 *pos, float unused, void *slot, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static __inline__ float Dot(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Scale(Vec2 *d, const Vec2 *a, float k)
{
    d->x = k * a->x;
    d->z = k * a->z;
}

static __inline__ void Push(Vec3 *pos, const Vec2 *dir, float k)
{
    pos->x += dir->x * k;
    pos->z += dir->z * k;
}

static __inline__ void Offset(Vec2 *d, const Vec3 *pos, const Vec2 *dir, float k)
{
    d->x = pos->x + dir->x * k;
    d->z = pos->z + dir->z * k;
}

static __inline__ unsigned char IsZero(float x)
{
    if (!(fabsf(x) <= 0.00001f))
        return 0;
    return 1;
}

static __inline__ void PlayAt(const Vec2 *at, const Body *body)
{
    Vec3 pos;

    pos.x = at->x;
    pos.z = at->z;
    pos.y = body->pos.y;
    if (D_00252844 != 0)
        SND_PlayPositionalSound(D_00252844, &pos, 0.0f, 0, D_0023CB38);
}

void func_1FBCC0(Entry *first, Motion *p1, Entry *second, Motion *p2, Vec2 *n, Vec2 *t, float depth)
{
    Vec2 j1;
    Vec2 j2;
    Vec2 hit;
    Body *b1 = first->body;
    Body *b2 = second->body;
    Collider *c1 = first->collider;
    Collider *c2 = second->collider;
    float m1 = c1->mass;
    float m2 = c2->mass;
    float u, v, r;
    float e1, e2;
    float ma, mb;
    float w1, w2, sum;

    u = Dot(n, &p1->dir) * p1->speed;
    v = Dot(n, &p2->dir) * p2->speed;
    r = 1.0f / (m1 + m2);
    e1 = (m2 * 1.5f * v + u * (m1 - m2 * 0.5f)) * r;
    e2 = (m1 * 1.5f * u + v * (m2 - m1 * 0.5f)) * r;
    Scale(&j1, n, e1 - u);
    Scale(&j2, n, e2 - v);
    ma = c1->mass;
    mb = c2->mass;
    w1 = p1->speed * ma;
    w2 = p2->speed * mb;
    sum = w1 + w2;
    if (IsZero(sum)) {
        float k = depth / (ma + mb);

        Push(&b1->pos, t, -k * ma);
        Push(&b2->pos, t, k * c2->mass);
    } else {
        float k = depth / sum;

        Push(&b1->pos, t, -k * w1);
        Push(&b2->pos, t, k * w2);
    }
    Offset(&hit, &b1->pos, t, p1->radius);
    c1->hit(b1, b2, &j1, &hit, 1);
    c2->hit(b2, b1, &j2, &hit, 1);
    if (p1->speed >= 0.06666667f || p2->speed >= 0.06666667f)
        PlayAt(&hit, b1);
}
