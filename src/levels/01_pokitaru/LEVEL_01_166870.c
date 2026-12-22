/* RAC5 role
 * Symbol: func_166870
 * Name: MoveObjectBySpringOffset
 * Kind: descriptive
 * Subsystem: Object movement / Spring
 * Confidence: high
 * Behavior: Steps a spring value toward the target for at most two steps and
 *   adds the given direction scaled by the new value to the object's position.
 * Evidence: The step count comes from D_001EF29C times 59.9988. Stiffness is
 *   0.02, damping 0.2 and the velocity limit 1000. Each step replaces the
 *   velocity instead of adding to it.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x166870; one complete USA placement
 */

/* LEVEL_01.REL:0x166870 */
typedef struct {
    char pad_00[0xA4];
    float pos;
    float vel;
} SpringState;

typedef struct {
    char pad_00[0x30];
    float p[3];
    char pad_3C[0x18];
    SpringState *spring;
} Obj;

extern float D_001EF29C;

static __inline__ int *MinP(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void Spring(float *pos, float *vel, float target, float k0, float k1, float limit, int steps)
{
    float acc;

    if (steps > 0) {
        do {
            acc = (target - *pos) * k0 - *vel * k1;
            *vel = acc;
            if (limit < acc) {
                *vel = limit;
            } else if (acc < -limit) {
                *vel = -limit;
            }
            steps--;
            *pos = *pos + *vel;
        } while (steps != 0);
    }
}

static __inline__ void Scale3(float *v, float k)
{
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
}

static __inline__ void Add3(float *d, float *s)
{
    d[0] = d[0] + s[0];
    d[1] = d[1] + s[1];
    d[2] = d[2] + s[2];
}

void func_166870(Obj *o, float *dir, float target)
{
    int n;
    int two;
    SpringState *s;
    float v[4];

    two = 2;
    n = (int)(D_001EF29C * 59.998802f);
    s = o->spring;
    Spring(&s->pos, &s->vel, target, 0.02f, 0.2f, 1000.0f, *MinP(&n, &two));
    v[0] = dir[0];
    v[1] = dir[1];
    v[2] = dir[2];
    v[3] = 0.0f;
    Scale3(v, s->pos);
    Add3(o->p, v);
}
