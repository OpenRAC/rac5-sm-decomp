/* RAC5 role
 * Symbol: func_151DF0
 * Name: ScatterEffectPuffs
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Emits puffs around the anchor while the counter exceeds one.
 * Evidence: Random angles feed sine and cosine and each call to func_0D41C0
 *   consumes one unit. The particle type is uncertain.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1530F0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad_00[8];
    float t_08;
} Fx;

typedef struct {
    char pad_00[0x58];
    Fx *fx_58;
} Obj;

extern int D_002D64C8;
extern Vec3 D_001C7180;
extern char D_001C01B8[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_103B00(Vec3 *dst, Mat4 *mat, Vec3 *v);
extern void func_0D41C0(int g, Vec3 *pos, char *tab, unsigned int color, int h, int i, float a, float b, float c, float d, float e, float f);

void func_151DF0(Obj *o)
{
    Fx *fx;
    float ang;
    float rad;
    float sc;
    Vec3 base;
    Vec3 dir;
    Vec3 pos;

    fx = o->fx_58;
    fx->t_08 = fx->t_08 + 0.8f;
    if (1.0f < fx->t_08) {
        func_103B00(&base, (Mat4 *)o, &D_001C7180);
        dir.y = 0.0f;
        if (1.0f < fx->t_08) {
            do {
                ang = (float)rand() * 4.656613e-10f * 2.0f * 3.1415927f;
                dir.x = cosf(ang);
                dir.z = sinf(ang);
                sc = 1.256f;
                rad = (float)rand() * 4.656613e-10f * sc;
                pos.x = base.x + dir.x * rad;
                pos.y = base.y + dir.y * rad;
                pos.z = base.z + dir.z * rad;
                func_0D41C0(D_002D64C8, &pos, D_001C01B8, 0xAA008800, 0, 0, 0.21f, 0.14f, -0.15f, (36.0f / STEP), 17.5f, 0.0f);
                fx->t_08 = fx->t_08 - 1.0f;
            } while (1.0f < fx->t_08);
        }
    }
}
