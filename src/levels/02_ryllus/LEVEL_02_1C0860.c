/* RAC5 role
 * Symbol: func_1C0860
 * Name: Razorback_UpdateStrike
 * Kind: descriptive
 * Subsystem: Enemies / Razorback
 * Confidence: high
 * Behavior: Model callback of the Razorback. In mode 15, when the byte after
 *   the mode is zero, it calls func_1C0248 when the animation time has reached
 *   1.1. In mode 18, while the animation time is between 0.267 and 0.433, it
 *   builds an upright frame from the position and the direction of joint 15 at
 *   the actor's height; when the hero is inside the area in front of that
 *   frame it deals the damage of tuning column 1 to the hero from the actor's
 *   position.
 * Evidence: The accepted activation code at LEVEL_02:0x1BDA40 stores the
 *   function as the model callback, next to the Razorback class slots.
 *   func_083378 returns the animation time, func_014EC0 tests the hero against
 *   a frame and func_01AE10 applies damage. The names of modes 15 and 18 are
 *   not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1C0860; one complete USA placement
 */

/* LEVEL_02.REL:0x1C0860 */
typedef struct {
    float right[4];
    float up[4];
    float forward[4];
    float position[4];
} Matrix;

typedef struct {
    char pad00[0x30];
    float position[4];
    char pad40[5];
    unsigned char mode;
    unsigned char mode_step;
} Actor;

typedef struct {
    int header[8];
    float values[1][4][4];
} TuningTable;

extern float D_0022CE08[4];
extern TuningTable D_0022ED80;
extern int D_0022F770;

extern float sqrtf(float x);
extern int func_014EC0(char *box, float height, float limit, float threshold);
extern int func_01AE10(int type, int mode, float *position, int direction, int source, float damage, float push);
extern int func_028A78(void);
extern float func_083378(void *actor);
extern float func_083888(Actor *actor, float *out, int joint);
extern void func_1C0248(Actor *actor);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float GetTuning(int column)
{
    return D_0022ED80.values[D_0022F770 - 1][func_028A78()][column];
}

static __inline__ void Set(float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static __inline__ void Normalize(float *v)
{
    float square = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

static __inline__ void Cross(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Orient(Matrix *m, const float *up)
{
    Cross(m->right, up, m->forward);
    m->right[3] = 0.0f;
    Normalize(m->right);
    Cross(m->up, m->forward, m->right);
    m->up[3] = 0.0f;
}

void func_1C0860(Actor *actor)
{
    float time;
    float damage;

    if (actor->mode == 15 && actor->mode_step == 0 && func_083378(actor) >= 1.1f) {
        func_1C0248(actor);
        return;
    }
    if (actor->mode == 18) {
        time = func_083378(actor);
        if (time >= 0.26666668f && time <= 0.43333334f) {
            Matrix box;

            func_083888(actor, box.right, 15);
            Set(box.forward, box.right[0], 0.0f, box.right[2]);
            Normalize(box.forward);
            Orient(&box, D_0022CE08);
            box.position[1] = actor->position[1];
            if (func_014EC0((char *)&box, 0.6f, 2.25f, 0.5f)) {
                damage = GetTuning(1);
                func_01AE10(2, 1, actor->position, 0, (int)actor, damage, 0.0f);
            }
        }
    }
}
