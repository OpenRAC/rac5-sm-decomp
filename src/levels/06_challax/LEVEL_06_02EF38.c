/* RAC5 role
 * Symbol: func_02EF38
 * Name: StepActorTowardPlayer
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Remembers the actor's position and runs one movement step of
 *   0.2. When the step returns 0, it turns the two direction fields of the
 *   output record toward the position returned by func_018B60 through the
 *   damped spring helper and returns 0. When the step returns 2, it returns 1
 *   if the actor moved at most 0.3 units in the horizontal plane; otherwise it
 *   returns 0.
 * Evidence: func_02E2E0 performs the step from the actor position,
 *   func_0136F0 springs the two direction fields toward the normalized
 *   horizontal difference, and the squared distance is compared with 0.09.
 *   That func_018B60 returns the player position is only assumed from its
 *   other callers.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x02EF38; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x02EF38 */
extern float sqrtf(float x);

typedef struct {
    char pad00[8];
    float vx;
    float vz;
} Out;

typedef struct {
    char pad00[0x30];
    float x;
    float y;
    float z;
    float w;
} Actor;

typedef struct {
    char pad00[0xC];
    float k;
} Aux;

typedef struct {
    float x;
    char pad04[4];
    float z;
} Player;

extern int func_02E2E0(float amount, char *out, char *actor, float *other, unsigned int flags);
extern char *func_018B60(void);
extern void func_0136F0(Actor *h, float *vx, float *vz, float *target, float *k);

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ void NormalizeXZ(float *v)
{
    float len;
    float root;
    float one = 1.0f;

    len = v[0] * v[0] + v[2] * v[2];
    if (len < 2.3841858e-7f) {
        return;
    }
    root = sqrtf(len);
    len = one / root;
    v[0] = len * v[0];
    v[2] = len * v[2];
}

static __inline__ void SubXZ(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = 0.0f;
    d[2] = a[2] - b[2];
}

int func_02EF38(Out *out, Actor *actor, Aux *other, unsigned int flags)
{
    float p[4];
    float dir[4];
    Player *pl;
    float dx;
    float dz;
    int r;

    Copy4(p, &actor->x);
    r = func_02E2E0(0.2f, (char *)out, (char *)actor, (float *)other, flags);
    if (r == 0) {
        pl = (Player *)func_018B60();
        SubXZ(dir, &pl->x, &actor->x);
        NormalizeXZ(dir);
        func_0136F0(actor, &out->vx, &out->vz, dir, &other->k);
        return 0;
    }
    if (r == 2) {
        dx = p[0] - actor->x;
        dz = p[2] - actor->z;
        if (dx * dx + dz * dz <= 0.09f) {
            return 1;
        }
    }
    return 0;
}
