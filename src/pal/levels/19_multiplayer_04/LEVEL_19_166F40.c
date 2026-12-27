/* RAC5 role
 * Symbol: func_166F40
 * Name: FireWeaponBarrel
 * Kind: inferred
 * Subsystem: Weapons / Projectile launch
 * Confidence: medium
 * Behavior: Fires one shot of an object for an owner. The muzzle position
 *   comes from one of two offsets chosen by the last argument; with a target
 *   the muzzle frame is turned toward it. A projectile is launched with a
 *   lifetime of range over speed, and on success the owner is notified, a
 *   light, three flashes and a sound are started at the muzzle, the other
 *   barrel is selected, the cooldown is set to 0.5 seconds and the shot count
 *   drops by one. Without an owner nothing happens.
 * Evidence: The caller LEVEL_17_15E408 counts the same cooldown down and
 *   requires a pending count before the call. func_167CC8 returns 40.0, by
 *   which the range is divided, and func_104E88 transforms D_001D7230 or
 *   D_001D7240 by the object matrix. func_167AB8 stores the damage, the owner
 *   and the lifetime in the new object. Which weapon this is has not been
 *   established.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1682B8
 */

/* LEVEL_19.REL:0x1682B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    int damage;
    char pad_04[4];
    float range;
} Tuning;

typedef struct {
    char pad_00[0x20];
    float cooldown;
    unsigned char other_barrel;
    char pad_25[3];
    int shots;
    char pad_2C[4];
    unsigned int flags;
} State;

typedef struct {
    Matrix matrix;
    char pad_40[0x14];
    Tuning *tuning;
    State *state;
} Object;

extern unsigned int D_001A2C64;
extern int D_001BF234;
extern char D_001CDF38[];
extern Vec4 D_001CDF48;
extern Vec4 D_001D7230;
extern Vec4 D_001D7240;

extern float sqrtf(float x);
extern void func_011ED0(Vec4 *position, float a, float b, float c, float d, float e);
extern void func_037058(void *owner);
extern void func_0D3B68(int first, Vec4 *position, char *data, float f0, float f1, float f2, float f3, float f4, float f5, unsigned int color, float f6, int blend, int texture, float f7, int a, int b, int c, unsigned int d);
extern void func_104E88(Vec4 *out, Matrix *matrix, Vec4 *offset);
extern int func_167AB8(Object *object, int damage, void *owner, Matrix *frame, float lifetime);
extern float func_167CC8(void);
extern int SND_PlayPositionalSound(int sound, Vec4 *position, float f0, int out, unsigned int id) __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void CopyMatrix(Matrix *out, Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static inline void Sub(Vec4 *out, Vec3 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float k = 1.0f / Sqrt(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline void SpawnFlash(Vec4 *position, float size, float spin, unsigned int color, int texture)
{
    func_0D3B68(0, position, D_001CDF38, size, 0.0f, (5.0000996589660645f / STEP), 1.0f, spin, -STEP, color, 1.0f, 1, texture, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_166F40(Object *object, Vec3 *target, void *owner, unsigned char barrel)
{
    State *state = object->state;
    Tuning *tuning = object->tuning;
    Matrix frame;

    if (owner == 0)
        return;
    CopyMatrix(&frame, &object->matrix);
    if (barrel)
        func_104E88(&frame.position, &object->matrix, &D_001D7230);
    else
        func_104E88(&frame.position, &object->matrix, &D_001D7240);
    if (target) {
        Sub(&frame.forward, target, &frame.position);
        Normalize(&frame.forward);
        Cross(&frame.right, &D_001CDF48, &frame.forward);
        Normalize(&frame.right);
        Cross(&frame.up, &frame.forward, &frame.right);
    }
    if (func_167AB8(object, tuning->damage, owner, &frame, tuning->range / func_167CC8())) {
        func_037058(owner);
        func_011ED0(&frame.position, 100.0f, 625.0f, 0.0f, 30.0f, 30.0f);
        SpawnFlash(&frame.position, 5.0f, (0.5f * STEP), 0xAA4080FF, 37);
        SpawnFlash(&frame.position, 4.0f, -(0.5f * STEP), 0xCC4080FF, 10);
        SpawnFlash(&frame.position, 3.25f, (0.20000001788139343f * STEP), 0x99FFFFFF, 37);
        if (D_001BF234)
            SND_PlayPositionalSound(D_001BF234, &frame.position, 0.0f, 0, D_001A2C64);
        state->other_barrel = !barrel;
        state->cooldown = 0.5f;
        state->shots--;
        state->flags |= 1;
    }
}
