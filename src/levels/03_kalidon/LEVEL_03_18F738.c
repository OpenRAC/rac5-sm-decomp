/* RAC5 role
 * Symbol: func_18F738
 * Name: PickRandomPointAround
 * Kind: descriptive
 * Subsystem: Actors / Targeting
 * Confidence: high
 * Behavior: Chooses a random unit direction. When probing is requested it
 *   takes a point five units from the global object's position in that
 *   direction, casts a 30-unit ray from the given object toward it, and
 *   accepts a hit on a surface whose flag 2 is set: the output is then the hit
 *   point and the optional second output the surface normal. After ten failed
 *   tries, or without probing, the output is a point six units away in a
 *   random direction and the second output is that direction.
 * Evidence: func_020A48 returns the distance and contact record of a ray
 *   against the level collision. The random direction uses two rand calls, one
 *   for the height and one for the angle. What surface flag 2 marks and which
 *   object D_0024FFC0 holds are not established here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18F738; one complete USA placement
 */

/* LEVEL_03.REL:0x18F738 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 normal;
    unsigned short surface;
    unsigned short pad_0E;
    const void *object;
    int hit_kind;
} Contact;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Obj;

extern Obj D_0024FFC0;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_020A48(float distance, float *output, Contact *contact, Vec3 *origin, Vec3 *direction, unsigned int mask, unsigned int value, unsigned int reject);

static __inline__ void RandDir(Vec3 *v)
{
    float angle;
    float c;
    float s2;
    float s;
    float r2;
    float r;

    v->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(angle);
    s2 = 1.0f - c * c;
    s = sqrtf(s2);
    if (angle < 0.0f) {
        s = -s;
    }
    r2 = 1.0f - v->z * v->z;
    r = sqrtf(r2);
    v->x = c * r;
    v->y = s * r;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len;
    float inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(len);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void func_18F738(Obj *o, Vec3 *out, int probe, Vec3 *normal)
{
    Vec3 dir;
    Contact hit;
    Vec3 p;
    float dist;
    unsigned int i;
    Obj *center;

    center = &D_0024FFC0;
    dist = 0.0f;
    for (i = 0; i < 10; i++) {
        RandDir(&dir);
        if (probe != 0) {
            AddScaled(&p, &center->pos_30, &dir, 5.0f);
            Sub(&dir, &p, &o->pos_30);
            Normalize(&dir);
            if (func_020A48(30.0f, &dist, &hit, &o->pos_30, &dir, 0x228, 0x200, 0) != 0 && (hit.surface & 2) != 0) {
                if (normal != 0) {
                    Copy(normal, &hit.normal);
                }
                AddScaled(out, &o->pos_30, &dir, dist);
                return;
            }
        }
    }
    RandDir(&dir);
    if (normal != 0) {
        Copy(normal, &dir);
    }
    AddScaled(out, &o->pos_30, &dir, 6.0f);
}
