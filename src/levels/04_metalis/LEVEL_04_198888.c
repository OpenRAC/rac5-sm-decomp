/* RAC5 role
 * Symbol: func_198888
 * Name: MoveSphereWithContact
 * Kind: descriptive
 * Subsystem: Collision / Moving object
 * Confidence: high
 * Behavior: Switches the object's own collision off while it works. It first
 *   tests a sphere of radius 0.3 at the end position; on overlap it adds the
 *   push vector to the position and stores the unit push direction as the
 *   contact normal. Then it sweeps from the start towards that position: on a
 *   hit it writes the hit point and sets the position 0.3 units before it.
 *   Returns 1 when either test found something, else 0.
 * Evidence: func_034BF0 sets and clears the lock bit of the object,
 *   func_01F828 returns the correction vector of a sphere overlap and
 *   func_020960 the distance along a ray, each with a contact record. The
 *   caller reads the kind field of that record after the call. What the unused
 *   second argument means is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x198888; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x198888 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Contact {
    Vec4 normal;
    void *obj;
    int kind;
} Contact;

extern float sqrtf(float x);
extern void func_034BF0(void *o, int on);
extern int func_01F828(Vec4 *pos, Vec4 *point, Vec4 *push, Vec4 *offset, float *dist, Contact *contact, Vec4 *center, int flags, int filter, int mode, float radius);
extern int func_020960(float range, float *dist, Contact *contact, Vec4 *from, Vec4 *dir, unsigned int mask, unsigned int value, unsigned int reject);

static __inline__ float Dot(Vec4 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Add(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec4 *d, Vec4 *a, Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Unit(Vec4 *d, Vec4 *s)
{
    float len;
    float inv;

    len = Sqrt(Dot(s, s));
    inv = 1.0f / len;
    d->x = inv * s->x;
    d->y = inv * s->y;
    d->z = inv * s->z;
}

static __inline__ float Normalize(Vec4 *v)
{
    float len2;
    float len;
    float inv;

    len2 = Dot(v, v);
    if (len2 < 2.3841858e-07f)
        return 0.0f;
    len = Sqrt(len2);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return len;
}

int func_198888(void *o, int unused, Vec4 *from, Vec4 *pos, Vec4 *point, Contact *contact)
{
    Vec4 push;
    Vec4 offset;
    Vec4 dir;
    float dist;
    float len;
    int hit;

    hit = 0;
    func_034BF0(o, 0);
    if (func_01F828(pos, point, &push, &offset, &dist, contact, pos, 0x28, 0, 0, 0.3f) != 0) {
        Add(pos, pos, &push);
        Unit(&contact->normal, &push);
        hit = 1;
    }
    Sub(&dir, pos, from);
    len = Normalize(&dir);
    if (func_020960(len, &dist, contact, from, &dir, 0x28, 0, 0) != 0) {
        hit = 1;
        AddScaled(point, from, &dir, dist);
        AddScaled(pos, from, &dir, dist - 0.3f);
    }
    func_034BF0(o, 1);
    return hit;
}
