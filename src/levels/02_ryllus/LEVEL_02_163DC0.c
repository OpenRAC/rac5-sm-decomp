/* RAC5 role
 * Symbol: func_163DC0
 * Name: ChooseGuardState
 * Kind: inferred
 * Subsystem: Actors / State selection
 * Confidence: medium
 * Behavior: Returns the next state number for an actor. It returns 9 when
 *   func_163FB8 finds a target. When the reference point is outside the
 *   trigger or farther than 30 units, it returns 3, or, if the actor is in
 *   state 10, moves two linked actors out of states 1 and 3 and returns 4.
 *   Otherwise it returns 7 when the actor is at most 3 units from a second
 *   object, else 3 or 4 depending on a counter.
 * Evidence: func_01ADF0 tests the trigger of the actor's settings,
 *   func_01ACB0 and func_01ACC0 return the two global positions, and
 *   func_163700 changes the state of the linked actors. The names of the
 *   states and what func_163FB8 searches for are still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x163DC0; one complete USA placement
 */

/* LEVEL_02.REL:0x163DC0 */
typedef struct {
    char pad0[0x45];
    unsigned char state;
} Mob;
typedef struct {
    void *target;
    char pad4[8];
    Mob *a;
    Mob *b;
} Cfg;
typedef struct {
    char pad0[0x68];
    int cnt;
} St;
typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    Cfg *cfg;
    St *st;
} Self;

extern int func_163FB8(Self *s);
extern int func_01ADF0(void *t);
extern float *func_01ACB0(void);
extern float *func_01ACC0(void);
extern void func_163700(Mob *m, int a, int b);
extern float sqrtf(float);

static __inline__ void SubXZ(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = 0.0f;
    d[2] = a[2] - b[2];
}

static __inline__ float NormalizeXZ(float *v)
{
    float len;
    float root;
    float one = 1.0f;

    len = v[0] * v[0] + v[2] * v[2];
    if (len < 2.3841858e-7f) {
        return 0.0f;
    }
    root = sqrtf(len);
    len = one / root;
    v[0] = len * v[0];
    v[2] = len * v[2];
    return root;
}

static __inline__ float DistanceToTarget(float *pos)
{
    float dir[3];
    float *target = func_01ACB0();

    SubXZ(dir, target, pos);
    return NormalizeXZ(dir);
}

static __inline__ int IsTargetNear(Self *self, float range)
{
    if (func_01ADF0(self->cfg->target) == 0)
        return 0;
    return DistanceToTarget(self->pos) <= range;
}

static __inline__ float DistSqToOther(float *pos)
{
    float *other = func_01ACC0();
    float dx = pos[0] - other[12];
    float dz = pos[2] - other[14];

    return dx * dx + dz * dz;
}

int func_163DC0(Self *self)
{
    Cfg *cfg;
    St *st;

    cfg = self->cfg;
    st = self->st;
    if (func_163FB8(self))
        return 9;
    if (!IsTargetNear(self, 30.0f)) {
        if (self->state != 10)
            return 3;
        if (cfg->a && (cfg->a->state == 1 || cfg->a->state == 3))
            func_163700(cfg->a, cfg->a->state, 4);
        if (cfg->b && (cfg->b->state == 1 || cfg->b->state == 3))
            func_163700(cfg->b, cfg->b->state, 4);
        return 4;
    }
    if (!(DistSqToOther(self->pos) <= 9.0f))
        return st->cnt >= 1 ? 3 : 4;
    return 7;
}
