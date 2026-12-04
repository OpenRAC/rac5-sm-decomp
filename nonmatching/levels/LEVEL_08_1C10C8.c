/* USA LEVEL_08.REL 0x1C10C8, 400-byte candidate.
 * gnu-ee-trial-divpad/gnu-ee-trial at -O2 -G0 linked 396 bytes with
 * 32 differing words, first at +0x20.
 * Reconcile the 01AE08 result/name and the caller return width, then combine the measured low-byte mask form with matching position/steering lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x40];
    void *alternate;
    void *target;
} State;

typedef struct {
    char pad00[0x20];
    float forward[3];
    float pad2C;
    float pos[3];
    char pad3C[0x18];
    State *state;
} Entity;

extern char *func_01ACA0(void);
extern int func_01AE08(void *target);
extern int func_1C1068(void *forward, void *direction, float dot);
extern float sqrtf(float value);

static __inline__ float Normalize(float *d)
{
    float len2;
    float root;
    float one;

    len2 = d[0] * d[0] + d[1] * d[1];
    if (len2 < 2.384185791015625e-07f)
        return 0.0f;

    one = 1.0f;
    root = sqrtf(len2);
    len2 = one / root;
    d[0] = len2 * d[0];
    d[1] = len2 * d[1];
    return root;
}

unsigned char func_1C10C8(Entity *o)
{
    State *state = o->state;
    Vec3 *target;
    const float *pos;
    float d[2];
    float *forward;
    float len;
    float dot;

    if ((unsigned char)(func_01AE08(state->target) ^ 1))
        return state->alternate == 0 ? 3 : 17;

    target = (Vec3 *)func_01ACA0();
    pos = o->pos;
    d[0] = target->x - o->pos[0];
    d[1] = target->z - pos[2];
    len = Normalize(d);
    forward = o->forward;
    dot = forward[0] * d[0] + forward[2] * d[1];
    if (len < 2.5f) {
        if (0.8999999761581421f <= dot)
            return 15;
        return func_1C1068(forward, d, dot);
    }
    if (0.8999999761581421f <= dot)
        return 8;
    return func_1C1068(forward, d, dot);
}
