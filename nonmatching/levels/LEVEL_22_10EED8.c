/* USA LEVEL_22:0x10EED8. Accumulates the active samples and contributes
 * the resulting angles and weights to the camera controls.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct {
    char pad00[0x28];
    float yaw, height, roll;
    unsigned char channel, send_yaw, send_pitch, send_x, send_y, send_z;
} Config;
typedef struct {
    Vec3 samples[6], average, reference;
    float weights[6], yaw, pitch, ticks;
    unsigned char active[6];
} State;
typedef struct { char pad00[0x54]; Config *config; State *state; } Obj;

extern char D_00186D40[];
extern const char D_00175240[];
extern float D_001752D8[];
extern void func_0319C0(void *);
extern char *func_000F48(void);
extern char *func_0031D0(void);
extern void func_0034C8(int, float, float, int);
extern void func_0035B8(int, int, float, float);
extern void func_003498(int, int, float, float);
extern void func_003468(int, int, float, float);
extern void func_003608(int, int, float, float);
extern float atan2f(float, float);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_10EED8(Obj *obj)
{
    State *state = obj->state;
    Config *cfg = obj->config;
    Vec3 *avg = &state->average;
    float total = 0.0f;
    unsigned char index = 0;

    func_0319C0(D_00186D40);
    avg->x = D_001752D8[0];
    avg->y = D_001752D8[1];
    avg->z = D_001752D8[2];
    do {
        if (state->active[index]) {
            const Vec3 *sample = &state->samples[index];
            const float *weight = &state->weights[index];
            avg->x += sample->x * *weight;
            avg->y += sample->y * *weight;
            avg->z += sample->z * *weight;
            total += *weight;
        }
        ++index;
    } while (index < 6);

    if (0.0f < total) {
        const Vec3 *axes;
        const Vec3 *ref;
        const char *camera;
        Vec3 delta;
        float gain, front, side;
        float inv = 1.0f / total;

        avg->x *= inv;
        avg->y *= inv;
        avg->z *= inv;
        camera = func_000F48() ? func_000F48() : D_00175240;
        if (camera != 0)
            ref = &state->reference;
        else
            ref = (const Vec3 *)0x30;
        delta.x = avg->x - ref->x;
        delta.y = avg->y - ref->y;
        delta.z = avg->z - ref->z;
        gain = state->ticks / 90.0f;
        if (1.0f < gain)
            gain = 1.0f;
        axes = (const Vec3 *)func_0031D0();
        front = -Dot(&delta, &axes[2]);
        side = -Dot(&delta, &axes[0]);
        if (cfg->send_yaw) {
            state->yaw = atan2f(front, side);
            func_0034C8(cfg->channel, state->yaw, gain * 0.1f, 1);
        }
        if (cfg->send_pitch) {
            float horizontal = __builtin_sqrtf(side * side + front * front);
            float up = Dot(&delta, &axes[1]);
            if (up != 0.0f) {
                state->pitch = atan2f(up, horizontal);
                func_0035B8(cfg->channel, 1, state->pitch, gain * 0.1f);
            }
        }
        if (cfg->send_y)
            func_003498(cfg->channel + 1, 0, cfg->height, gain * 0.1f);
        if (cfg->send_x)
            func_003468(cfg->channel + 1, 0, cfg->yaw, gain * 0.1f);
        if (cfg->send_z)
            func_003608(cfg->channel + 1, 0, cfg->roll, gain * 0.1f);
    }
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_22 972/1008 bytes, 242 differing words, first at +0x0.
 * LEVEL_23 972/1008 bytes, 244 differing words, first at +0x0.
 * Reopening condition
 * Resolve the camera availability branch and per-placement camera channel
 * contract, then compare the atan2f and sqrtf fallback sites.
 */
