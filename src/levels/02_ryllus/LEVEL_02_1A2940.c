/* RAC5 role
 * Symbol: func_1A2940
 * Name: Level02Statue_update
 * Kind: descriptive
 * Subsystem: Level logic / Statue
 * Confidence: high
 * Behavior: Per-frame update of a pair of sliding halves. State 0 waits
 *   until the timer reaches the period, state 1 moves the halves apart along
 *   their own directions up to a limit, state 3 waits until the timer drops
 *   below the period, and state 2 moves them back. Returns nothing.
 * Evidence: The function is the update slot of the class Level02Statue.
 *   func_1A3740 places each half and registers its box again. The step is
 *   D_0021D5EC and the limit D_0021D5F0. State 2 adds the step to local
 *   vectors that it does not set first; the reason is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A2940; one complete USA placement
 */

/* LEVEL_02.REL:0x1A2940 */
extern float fabsf(float x);

typedef struct {
    float direction[3];
    char pad_0C[0x30 - 0xC];
    float position[3];
} Leaf;

typedef struct {
    float period;
    float distance;
    Leaf *left;
    Leaf *right;
} Door;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x54 - 0x46];
    Door *door;
    char pad_58[0x70 - 0x58];
    float timer;
} Obj;

extern float D_0021D5EC[1];
extern float D_0021D5F0[1];
extern void func_1A3740(Leaf *l, float *p);

static __inline__ int ToBool(unsigned char value)
{
    return value;
}

static __inline__ int IsEqual(float a, float b)
{
    return ToBool(fabsf(a - b) <= 1.0e-05f);
}

static __inline__ void Along(float *d, float *p, float *v, float k)
{
    d[0] = p[0] + v[0] * k;
    d[1] = p[1] + v[1] * k;
    d[2] = p[2] + v[2] * k;
}

static __inline__ void Shift(float *d, float *v, float k)
{
    d[0] += v[0] * k;
    d[1] += v[1] * k;
    d[2] += v[2] * k;
}

void func_1A2940(Obj *o)
{
    Door *d;
    float a[3];
    float b[3];
    float c[3];

    d = o->door;
    if (o->state == 0) {
        if (o->timer > d->period || IsEqual(d->period, o->timer)) {
            o->state = 1;
            d->distance = 0.0f;
            o->timer = d->period;
        }
    } else if (o->state == 1) {
        float step;

        d->distance += D_0021D5EC[0];
        step = D_0021D5EC[0];
        if (d->distance >= D_0021D5F0[0]) {
            step += D_0021D5F0[0] - d->distance;
            d->distance = D_0021D5F0[0];
            o->state = 3;
        }
        Along(a, d->left->position, d->left->direction, -step);
        Along(b, d->right->position, d->right->direction, step);
        func_1A3740(d->left, a);
        func_1A3740(d->right, b);
    } else if (o->state == 2) {
        float step;

        d->distance -= D_0021D5EC[0];
        step = -D_0021D5EC[0];
        if (d->distance <= 0.0f) {
            step -= d->distance;
            d->distance = 0.0f;
            o->state = 0;
        }
        Shift(a, d->left->direction, step);
        Shift(c, d->right->direction, -step);
        func_1A3740(d->left, a);
        func_1A3740(d->right, c);
    } else if (o->state == 3) {
        if (o->timer < d->period)
            o->state = 2;
    }
}
