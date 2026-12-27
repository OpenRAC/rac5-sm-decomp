/* RAC5 role
 * Symbol: func_14A438
 * Name: FireAimedShot
 * Kind: descriptive
 * Subsystem: Weapons / Turret
 * Confidence: medium
 * Behavior: Fires one shot from an object with two muzzles. It copies the
 *   matrix of the object, moves it to the left or right muzzle, turns it
 *   toward the target when there is one and creates the shot with a flight
 *   time from the range; on success it emits three muzzle particles, plays the
 *   shot sound, stores the other side for the next shot and restarts the fire
 *   timer.
 * Evidence: The muzzle offsets D_001D4858 and D_001D4868 go through
 *   func_104E88, the shot comes from func_167AB8, the particles from
 *   func_011ED0 and func_0D3B68, and the sound import SND_PlayPositionalSound
 *   names the sound call. The kind of object is not named.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x14B720
 */

/* LEVEL_19.REL:0x14B720 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct {
    int kind;
    char pad04[8];
    float range;
} Settings;

typedef struct {
    char pad00[0x20];
    float timer;
    unsigned char next_side;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x14];
    Settings *settings;
    State *state;
} Obj;

typedef struct Sound Sound;

extern Vec3 D_001CDF48;
extern char D_001CDF38[];
extern Vec4 D_001D4858;
extern Vec4 D_001D4868;
extern Sound *D_001BEB64;
extern void *D_001A2C64;

extern float sqrtf(float x);
extern void func_104E88(Vec4 *out, Matrix *matrix, Vec4 *point);
extern float func_167CC8(void);
extern void *func_167AB8(Obj *source, int kind, void *owner, Matrix *matrix, float time);
extern void func_011ED0(Vec4 *pos, float a, float b, float c, float d, float e);
extern void func_0D3B68(int layer, Vec4 *pos, void *shape, float width, float width_end, unsigned int color, float height, float height_end,
                        float spin, float fade_in, float fade_out, int blend, int life, float delay, int faces, int flags, int owner, unsigned int tag);
extern void SND_PlayPositionalSound(Sound *sound, Vec4 *pos, float delay, void **handle, void *owner)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void EmitFlash(Vec4 *pos, unsigned int color, int life, float size, float spin)
{
    func_0D3B68(0, pos, D_001CDF38, size, 0.0f, color, (5.0000996589660645f / STEP), 1.0f, spin, -STEP, 1.0f, 1, life, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_14A438(Obj *o, Vec3 *target, void *owner, unsigned char side)
{
    Matrix matrix;
    State *state = o->state;
    Settings *settings = o->settings;

    CopyMatrix(&matrix, &o->matrix);
    if (side)
        func_104E88(&matrix.pos, &o->matrix, &D_001D4858);
    else
        func_104E88(&matrix.pos, &o->matrix, &D_001D4868);
    if (target != 0) {
        Sub((Vec3 *)&matrix.forward, target, (Vec3 *)&matrix.pos);
        Normalize((Vec3 *)&matrix.forward);
        Cross((Vec3 *)&matrix.right, &D_001CDF48, (Vec3 *)&matrix.forward);
        Normalize((Vec3 *)&matrix.right);
        Cross((Vec3 *)&matrix.up, (Vec3 *)&matrix.forward, (Vec3 *)&matrix.right);
    }
    if (func_167AB8(o, settings->kind, owner, &matrix, settings->range / func_167CC8()) == 0)
        return;
    func_011ED0(&matrix.pos, 100.0f, 625.0f, 0.0f, 30.0f, 30.0f);
    EmitFlash(&matrix.pos, 0xAA4080FF, 0x25, 5.0f, (0.5f * STEP));
    EmitFlash(&matrix.pos, 0xCC4080FF, 0xA, 4.0f, -(0.5f * STEP));
    EmitFlash(&matrix.pos, 0x99FFFFFF, 0x25, 3.25f, (0.20000001788139343f * STEP));
    if (D_001BEB64 != 0)
        SND_PlayPositionalSound(D_001BEB64, &matrix.pos, 0.0f, 0, D_001A2C64);
    state->next_side = !side;
    state->timer = 0.5f;
}
