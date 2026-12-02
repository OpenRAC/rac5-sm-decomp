/* USA LEVEL_19:0x14A438. Builds the effect transform, creates the
 * effect handle, and submits the particle and positional sound requests.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 x, y, z, position; } Matrix;
typedef struct {
    int model;
    char pad04[8];
    float scale;
} Config;
typedef struct {
    char pad00[0x20];
    float timer;
    unsigned char side;
} State;
typedef struct {
    Matrix transform;
    char pad40[0x14];
    Config *config;
    State *state;
} Obj;
typedef struct Sound Sound;
typedef struct SoundHandle SoundHandle;

extern Vec4 D_001D4858, D_001D4868;
extern Vec3 D_001CDF48;
extern const char D_001CDF38[];
extern Sound *D_001BEB64;
extern unsigned int D_001A2C64;
extern void func_104E88(Vec4 *, const Matrix *, const Vec4 *);
extern float func_167CC8(void);
extern void *func_167AB8(const Obj *, int, void *, Matrix *, float);
extern void func_011ED0(float, float, float, float, float, const Vec4 *);
extern void func_0D3B68(float, float, float, float, float, float, float, float,
                         int, const Vec4 *, const char *, unsigned int,
                         int, int, int, int, int, int);
extern void SND_PlayPositionalSound(Sound *, const Vec4 *, float, SoundHandle **, unsigned int)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static __inline__ void Normalize(Vec4 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < 2.384185791015625e-7f)) {
        float scale = 1.0f / __builtin_sqrtf(length2);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_14A438(Obj *obj, const Vec3 *target, void *owner, unsigned char side)
{
    Matrix transform = obj->transform;
    Config *config = obj->config;
    State *state = obj->state;
    float units;

    if (side)
        func_104E88(&transform.position, &obj->transform, &D_001D4858);
    else
        func_104E88(&transform.position, &obj->transform, &D_001D4868);
    if (target) {
        Vec4 up;

        transform.z.x = target->x - transform.position.x;
        transform.z.y = target->y - transform.position.y;
        transform.z.z = target->z - transform.position.z;
        Normalize(&transform.z);
        up.x = D_001CDF48.x;
        up.y = D_001CDF48.y;
        up.z = D_001CDF48.z;
        Cross(&transform.x, &up, &transform.z);
        Normalize(&transform.x);
        Cross(&transform.y, &transform.z, &transform.x);
    }
    units = func_167CC8();
    if (func_167AB8(obj, config->model, owner, &transform, config->scale / units)) {
        func_011ED0(100.0f, 625.0f, 0.0f, 30.0f, 30.0f, &transform.position);
        func_0D3B68(5.0f, 0.0f, 5.0000996589660645f, 1.0f, 0.5f, -1.0f, 1.0f, 0.0f,
                    0, &transform.position, D_001CDF38, 0xaa4080ff, 1, 37, 1, 0, 0, -1);
        func_0D3B68(4.0f, 0.0f, 5.0000996589660645f, 1.0f, -0.5f, -1.0f, 1.0f, 0.0f,
                    0, &transform.position, D_001CDF38, 0xcc4080ff, 1, 10, 1, 0, 0, -1);
        func_0D3B68(3.25f, 0.0f, 5.0000996589660645f, 1.0f, 0.20000001788139343f, -1.0f, 1.0f, 0.0f,
                    0, &transform.position, D_001CDF38, 0x99ffffff, 1, 37, 1, 0, 0, -1);
        if (D_001BEB64)
            SND_PlayPositionalSound(D_001BEB64, &transform.position, 0.0f, 0, D_001A2C64);
        state->side = !side;
        state->timer = 0.5f;
    }
}

/* Local comparison with pinned.
 * LEVEL_19 1292/1288 bytes, 305 differing words, first at +0x0.
 * Reopening condition
 * Trace the remaining particle helper field names and compare the transform
 * aggregate copy and saved-register lifetimes with the three differently
 * shaped leads.
 */
