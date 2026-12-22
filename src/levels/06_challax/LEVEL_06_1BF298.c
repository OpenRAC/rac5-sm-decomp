/* RAC5 role
 * Symbol: func_1BF298
 * Name: EmitExhaustParticles
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Fills a particle cone from an object's axes and position, with
 *   the forward axis reversed, a fixed half-angle cosine, zero emission speeds
 *   and a base velocity scaled from the global player record. It adds the
 *   frame fraction to 3.33 and, when the rounded-down count is positive, emits
 *   that many particles from the pool created for this effect.
 * Evidence: The cone record, its count and the two timing values go to
 *   func_0FB7A8, the pool handle D_001F7FCC is created by the setup of the
 *   same effect, and the reversed forward axis suggests exhaust. What object
 *   owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1BF298; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1BF298 */
struct Cone {
    float right[3];
    float up[3];
    float forward[3];
    float position[3];
    float cosine;
    float speed_min;
    float speed_max;
    void *sprite;
    float velocity[3];
};

struct Obj {
    float right[3];
    char pad_0C[4];
    float up[3];
    char pad_1C[4];
    float forward[3];
    char pad_2C[4];
    float position[3];
};

struct Glob {
    char pad_00[0x1B4];
    float v_1B4[3];
    char pad_1C0[0x270 - 0x1C0];
    float f_270;
};

extern struct Glob D_00221EC0;
extern char D_00385568[];
extern void *D_001F7FCC;

extern float floorf(float x);
extern void func_0FB7A8(void *pool, struct Cone *cone, int count, float phase, float step);

static __inline__ void CopyVec(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void NegVec(float *d, float *s)
{
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
}

static __inline__ void ScaleVec(float *d, float *s, float k)
{
    d[0] = k * s[0];
    d[1] = k * s[1];
    d[2] = k * s[2];
}

void func_1BF298(struct Obj *o, float fraction)
{
    struct Cone cone;
    float scale;
    float count;
    float step;
    float least;
    void *pool;

    step = 0.29999998f;
    scale = D_00221EC0.f_270 * 30.0f * 0.25f;
    ScaleVec(cone.velocity, D_00221EC0.v_1B4, scale);
    cone.cosine = 0.923879504f;
    CopyVec(cone.position, o->position);
    NegVec(cone.forward, o->forward);
    CopyVec(cone.right, o->right);
    CopyVec(cone.up, o->up);
    cone.speed_min = 0;
    cone.speed_max = 0;
    cone.sprite = D_00385568;
    pool = D_001F7FCC;
    least = cone.speed_min;
    count = floorf(fraction + 3.3333335f);
    if (least < count) {
        func_0FB7A8(pool, &cone, (int)count, (1.0f - fraction) * step, step);
    }
}
