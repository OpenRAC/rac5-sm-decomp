typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 v;
    float speed;
} Move;

typedef struct {
    float spd_00;
    float f_04;
    char pad_08[0xC];
    float f_14;
    char pad_18[4];
} Gear;

typedef struct {
    char pad_00[0xC0];
    Move move_C0;
    char pad_D4[0x100 - 0xD4];
    short state_100;
    char pad_102[0x210 - 0x102];
    float dir_210[3];
    char pad_21C[0x240 - 0x21C];
    float rate_240;
    char pad_244[0x26C - 0x244];
    float speed_26C;
    char pad_270[0x960 - 0x270];
    unsigned long long flags_960;
} Hero;

extern Gear HERO_MOVE_GEAR[];
extern float sqrtf(float x);
extern void APPLY_HERO_MOVE(Hero *h);

static __inline__ void Normalize(float *out, Vec4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.384185791015625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    out[0] = inv * v->x;
    out[1] = inv * v->y;
    out[2] = inv * v->z;
}
