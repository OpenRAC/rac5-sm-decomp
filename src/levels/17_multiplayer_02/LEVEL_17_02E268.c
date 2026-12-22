/* RAC5 role
 * Symbol: func_02E268
 * Name: StepActorTowardTarget
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Remembers the position of an actor and runs one path step of 0.2
 *   with func_02D698. When the step returns 0, turns the two direction values
 *   of the path record toward the target object with func_013200 and returns
 *   0. When the step returns 2, returns 1 if the actor moved at most 0.3 units
 *   in the horizontal plane. In every other case returns 0.
 * Evidence: The direction passed to func_013200 is the normalized offset
 *   between the two positions at 0x30, and the squared distance is compared
 *   with 0.09. The last argument holds the path flags and is only passed on.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x02E268; one complete USA placement
 */

/* LEVEL_17.REL:0x02E268 */
typedef struct {
    char pad_00[0x30];
    float pos[4];
} Obj;

typedef struct {
    char pad_00[8];
    float a8[1];
    float aC[2];
} Rec;

extern float sqrtf(float x);

extern int func_02D698(float amount, Rec *r, Obj *o, void *c, unsigned int flags);
extern void func_013200(Obj *o, float *a, float *b, float *d, float *e);

static __inline__ void vsub(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

int func_02E268(Rec *r, Obj *o, void *c, Obj *t, void *e)
{
    float q[4];
    float d[3];
    float len2;
    float inv;
    float dx;
    float dz;
    int res;

    Copy4(q, o->pos);
    res = func_02D698(0.2f, r, o, c, (unsigned long)e);
    if (res == 0) {
        vsub(d, t->pos, o->pos);
        len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (!(len2 < 2.384185791015625e-07f)) {
            inv = 1.0f / sqrtf(len2);
            d[0] = d[0] * inv;
            d[1] = d[1] * inv;
            d[2] = d[2] * inv;
        }
        func_013200(o, r->a8, r->aC, d, (float *)((char *)c + 0xC));
        return 0;
    }
    if (res == 2) {
        dx = q[0] - o->pos[0];
        dz = q[2] - o->pos[2];
        if (dx * dx + dz * dz <= 0.09f) {
            return 1;
        }
    }
    return 0;
}
