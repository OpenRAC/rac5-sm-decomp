/* RAC5 role
 * Symbol: func_02EA00
 * Name: StepMoveOrSteerToTarget
 * Kind: descriptive
 * Subsystem: Actor movement / Steering
 * Confidence: medium
 * Behavior: Saves the object's position and runs func_02DE70 on it. When
 *   that returns 0, it computes the unit direction to the target object and
 *   passes it to func_013260, then returns 0. When it returns 2, it returns 1
 *   if the object moved at most 0.3 units horizontally, otherwise 0. Any other
 *   result returns 0.
 * Evidence: func_02DE70 steers the actor or restarts its action and returns
 *   a status code. func_013260 steps two damped axes of a heading toward a
 *   target direction. The limit 0.09 is compared with a squared horizontal
 *   distance.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x02EA00; one complete USA placement
 */

/* LEVEL_16.REL:0x02EA00 */
typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct Obj {
    char pad[0x30];
    Vec4 pos;
} Obj;

extern float sqrtf(float x);
extern int func_02DE70(char *m, Obj *actor, char *other, Bytes_t s, unsigned long flags);
extern void func_013260(Obj *o, char *a, char *b, float *d, char *c);

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Sub3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot3(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static __inline__ int Normalize(Vec3 *d, Vec3 *s)
{
    float l = Dot3(s, s);
    float k;

    if (l < 2.3841858e-07f)
        return 0;
    k = 1.0f / sqrtf(l);
    Scale3(d, s, k);
    return 1;
}

int func_02EA00(char *a, Obj *o, char *c, Obj *t, Bytes_t s, unsigned long e)
{
    Vec4 save;
    Bytes_t tmp;
    Vec3 d;
    int r;

    Copy4(&save, &o->pos);
    tmp = s;
    r = func_02DE70(a, o, c, tmp, e);
    if (r == 0) {
        Sub3(&d, (Vec3 *)&t->pos, (Vec3 *)&o->pos);
        Normalize(&d, &d);
        func_013260(o, a + 8, a + 0xC, (float *)&d, c + 0xC);
        return 0;
    }
    if (r != 2)
        return 0;
    {
        float dx = save.x - o->pos.x;
        float dz = save.z - o->pos.z;
        return dx * dx + dz * dz <= 0.09f;
    }
}
