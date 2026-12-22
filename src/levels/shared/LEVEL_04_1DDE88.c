/* RAC5 role
 * Symbol: func_1DDE88
 * Name: UpdateDrivenSpeed
 * Kind: descriptive
 * Subsystem: Object movement / Driven speed
 * Confidence: high
 * Behavior: Accelerates with the forward input up to the limit and with the
 *   backward input down to the negative limit. With both or neither, decays
 *   the speed to zero. Then moves the object along its first axis by the
 *   speed.
 * Evidence: The parameters at +0x04, +0x08 and +0x0C are the acceleration,
 *   the decay and the limit. Only X and Z are moved, and no time factor is
 *   applied here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1DDE88, LEVEL_08.REL + 0x204E00; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x1DDE88 */
typedef struct {
    char pad00[0x100];
    float speed;
} Sub;

typedef struct {
    float dx;
    float dy;
    float dz;
    char pad0C[0x24];
    float x;
    float y;
    float z;
    char pad3C[0x1C];
    Sub *sub;
} Obj;

static __inline__ float *MaxP(float *a, float *b)
{
    if (*b < *a) {
        return a;
    }
    return b;
}

static __inline__ float *MinP(float *a, float *b)
{
    if (*b < *a) {
        return b;
    }
    return a;
}

void func_1DDE88(Obj *o, int fwd, int back, float *p)
{
    Sub *s;
    float *pos;
    float v;

    s = o->sub;
    if ((fwd != 0 && back != 0) || (fwd == 0 && back == 0)) {
        if (s->speed > 0.0f) {
            s->speed = s->speed - p[2];
            if (s->speed < 0.0f) {
                s->speed = 0.0f;
            }
        } else if (s->speed < 0.0f) {
            s->speed = s->speed + p[2];
            if (s->speed > 0.0f) {
                s->speed = 0.0f;
            }
        }
    } else if (fwd != 0) {
        float up;

        up = s->speed + p[1];
        s->speed = *MinP(&p[3], &up);
    } else {
        float lim;
        float down;

        down = s->speed - p[1];
        lim = -p[3];
        s->speed = *MaxP(&down, &lim);
    }
    v = s->speed;
    pos = &o->x;
    pos[0] = pos[0] + o->dx * v;
    pos[2] = pos[2] + o->dz * v;
}
