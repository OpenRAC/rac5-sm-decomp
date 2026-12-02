/* LEVEL_08:0x17B338 -- placement copy of LEVEL_04_16FF90.c: sets an object's heading from a random-perturbed cross product. */
struct Target;
typedef void (*ArrivalCallback)(struct Target *target, int mode);

struct Target {
    char pad0[0x30];
    float pos[4];
    char pad40[0x18];
    unsigned char *data;
};

typedef struct {
    float dir[3];
    float speed;
    char pad10[4];
    struct Target *target;
    ArrivalCallback arrive;
    int mode;
} Homing;

struct Pickup {
    char pad0[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    Homing *h;
};

extern float D_00261B08[3];
extern float D_0026AA88;
extern int rand(void);
extern float sqrtf(float);

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Cross3(float *out, float *a, float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

void func_17B338(struct Pickup *pickup, struct Target *target, ArrivalCallback arrive)
{
    Homing *h = pickup->h;
    float d[3];
    float cr[3];
    float *dv = D_00261B08;
    float len2;
    float jitter;
    float inv;
    float len;
    float base;
    float range;

    pickup->mode = 3;
    h->arrive = arrive;
    h->target = target;
    h->dir[0] = 0.10000001f * dv[0];
    range = 0.0f;
    h->dir[1] = 0.10000001f * dv[1];
    h->dir[2] = dv[2] * 0.10000001f;
    base = D_0026AA88;
    Sub3(d, target->pos, pickup->pos);
    Cross3(cr, dv, d);
    jitter = (float)rand() * 0x1p-31f * range + base;
    h->dir[0] = h->dir[0] + cr[0] * jitter;
    h->dir[1] = h->dir[1] + cr[1] * jitter;
    h->dir[2] = h->dir[2] + cr[2] * jitter;
    len2 = h->dir[0] * h->dir[0] + h->dir[1] * h->dir[1] + h->dir[2] * h->dir[2];
    if (len2 < 0x1p-22f) {
        len = 0.0f;
    } else {
        float s = sqrtf(len2);

        inv = 1.0f / s;
        len = s;
        h->dir[0] = h->dir[0] * inv;
        h->dir[1] = h->dir[1] * inv;
        h->dir[2] = h->dir[2] * inv;
    }
    h->speed = len;
}
