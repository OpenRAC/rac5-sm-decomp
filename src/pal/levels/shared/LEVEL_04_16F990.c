/* RAC5 role
 * Symbol: func_16F990
 * Name: StepActorGravity
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Moves by 1/25 of the velocity, then subtracts 0.392 from vertical speed and
 *   caps it at ten. Applies the state returned by a successful floor check.
 * Evidence: The position uses all three old velocity components. Only a successful call
 *   to func_170518 changes the state.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x170CB8
 */
typedef struct Rec {
    float v[3];
} Rec;

typedef struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad1[0x45 - 0x3C];
    unsigned char state;
    char pad2[0x58 - 0x46];
    Rec *rec;
} Obj;

struct Obj170518;
extern int func_170518(struct Obj170518 *o, int *out);

static __inline__ void Scale3(float *dst, float *a, float k)
{
    dst[0] = a[0] * k;
    dst[1] = a[1] * k;
    dst[2] = a[2] * k;
}

static __inline__ void AddTo3(float *dst, float *b)
{
    dst[0] = dst[0] + b[0];
    dst[1] = dst[1] + b[1];
    dst[2] = dst[2] + b[2];
}

static __inline__ float *MinF(float *limit, float *value)
{
    return (*value < *limit) ? value : limit;
}

void func_16F990(Obj *o)
{
    float step[3];
    int b;
    float lim;
    float *velocity_y;
    Rec *r;

    r = o->rec;
    Scale3(step, r->v, (1.0f / 25.0f));
    AddTo3(o->pos, step);
    velocity_y = &r->v[1];
    *velocity_y = *velocity_y + -0.392f;
    lim = 10.0f;
    *velocity_y = *MinF(&lim, velocity_y);
    if (func_170518((struct Obj170518 *)o, &b)) {
        o->state = (unsigned char)b;
    }
}
