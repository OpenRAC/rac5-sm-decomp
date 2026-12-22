/* RAC5 role
 * Symbol: func_140F38
 * Name: CheckTargetLineOfSight
 * Kind: descriptive
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Without a target it clears the cached result and returns 0.
 *   Otherwise it advances the actor by 0.2 seconds of motion and the target by
 *   a time from the target's class table, and writes the unit direction and
 *   distance between them to the optional outputs. If no result is cached it
 *   runs func_0213A0 along that direction with a flag bit set on the state,
 *   then caches and returns 1 when nothing is hit or the target itself is hit,
 *   and 2 when something else blocks the way.
 * Evidence: func_0213A0 is the shared mesh contact query and receives the
 *   distance, start and direction; the contact's object is compared with the
 *   state's target. The unit of the lead times and the meaning of flag bit 3
 *   are inferred from use only.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x140F38; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x140F38 */
typedef struct { float x, y, z, w; } V4;
typedef struct Obj Obj;
typedef struct {
    char p0[4];
    char *tab;
} Kind;
struct Obj {
    char p0[0x10];
    V4 vel;
    char p1[0x10];
    V4 pos;
    Kind *kind;
    unsigned char idx;
};
typedef struct {
    char p0[0xC];
    unsigned short flags;
    char p1[0x5E];
    Obj *target;
    char p2[0x70];
    int cache;
} St;
typedef struct {
    char p0[0x10];
    Obj *hit;
    int type;
    char p1[8];
} Hit;

extern float sqrtf(float);
extern int func_0213A0(float distance, float *output, Hit *contact, V4 *start, V4 *direction, unsigned int mask, unsigned int value, unsigned int reject);

static inline void madd(V4 *o, V4 *p, V4 *v, float k)
{
    o->x = p->x + v->x * k;
    o->y = p->y + v->y * k;
    o->z = p->z + v->z * k;
}

static inline float Normalize(V4 *v)
{
    float l2;
    float len;
    float inv;

    l2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (l2 < 2.384185791015625e-07f)
        return 0.0f;
    len = sqrtf(l2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

int func_140F38(Obj *a, St *s, float *outDir, float *outLen)
{
    V4 p0;
    V4 p1;
    V4 d;
    Hit h;
    float fraction;
    Obj *t;
    float len;
    float k;
    int r;

    t = s->target;
    if (t == 0) {
        s->cache = 0;
        return 0;
    }
    madd(&p0, &a->pos, &a->vel, 0.2f);
    k = *(float *)(t->kind->tab + t->idx * 0x34 + 0x28);
    madd(&p1, &t->pos, &t->vel, k);
    d.x = p1.x - p0.x;
    d.y = p1.y - p0.y;
    d.z = p1.z - p0.z;
    len = Normalize(&d);
    if (outDir) {
        outDir[0] = d.x;
        outDir[1] = d.y;
        outDir[2] = d.z;
    }
    if (outLen)
        *outLen = len;
    if (s->cache != 0)
        return s->cache;
    s->flags |= 8;
    r = func_0213A0(len, &fraction, &h, &p0, &d, 0x69, 9, 0);
    s->flags &= 0xFFF7;
    if (r == 0) {
        s->cache = 1;
        return 1;
    }
    if (h.type == 2 && h.hit == s->target) {
        s->cache = 1;
        return 1;
    }
    s->cache = 2;
    return 2;
}
