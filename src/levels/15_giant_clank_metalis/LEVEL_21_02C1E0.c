/* RAC5 role
 * Symbol: func_02C1E0
 * Name: SpawnParticleOfVariant
 * Kind: descriptive
 * Subsystem: Effects / Debris particles
 * Confidence: medium
 * Behavior: Takes one free record from the owner through func_080558 and
 *   returns 0 when none is left. Otherwise it stores the variant, a life of
 *   180 and the scale, copies the 3x3 matrix, transforms the variant's scaled
 *   offset into the start position, and starts the motion with a random unit
 *   direction and a random angle between the two limits of the settings. A
 *   zero colour is replaced by the level colour with full alpha. Returns the
 *   address of the record's position.
 * Evidence: func_0E6620 builds a unit vector from two random numbers and
 *   func_027D48 stores the two size vectors and the cosine and sine pair in
 *   the motion block. The neighbouring accepted allocator fills the same
 *   record from three given axes. What the particles show is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x02C1E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x02C1E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[9];
} Mat3;

typedef struct {
    Vec3 dir;
    float size;
} Size;

typedef struct {
    char pad00[0x14];
    float angleLo;
    float angleHi;
    char pad1C[0xC];
    char range[1];
} Settings;

typedef struct {
    char pad00[0xCC];
    Vec3 offset;
    char padD8[0xC];
} Variant;

typedef struct {
    char pad00[0x1C];
    Settings *settings;
    Variant *variants;
} Owner;

typedef struct {
    Mat3 basis;
    Vec3 pos;
    char motion[0x38];
    int w68;
    float scale;
    float life;
    float reach;
    char pad78[4];
    unsigned int color;
    int variant;
} Rec;

extern unsigned int *D_0015B710;
extern char D_0017CD40[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern Rec *func_080558(int *count, Owner *owner, int n);
extern void func_0EABF0(float *out, float *m, float *v);
extern void func_0E6620(float *out, float a, float b);
extern void func_027D48(void *out, void *in, void *range, void *size, void *dir, float s, float c);

static __inline__ float RandStep(float x)
{
    float q = (float)(int)(x * 7.8263793e-06f);

    return fabsf((x - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Scale(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ float RandomDir(float *v)
{
    float x;
    float r1;
    float r2;

    x = (float)rand();
    r1 = RandStep(x);
    r2 = RandStep(r1);
    func_0E6620(v, x, r1);
    return r2;
}

Vec3 *func_02C1E0(Owner *owner, int variant, Mat3 *m, Size *size, unsigned int color, float scale)
{
    Rec *rec;
    Settings *set;
    int n;
    Variant *var;
    Vec3 offset;
    Vec3 dims;
    float v[4];
    float r2;
    float t;
    float cs;
    float sn;
    float lo;
    float hi;

    rec = func_080558(&n, owner, 1);
    if (n == 0)
        return 0;
    set = owner->settings;
    rec->variant = (unsigned char)variant;
    rec->life = 180.0f;
    rec->reach = 1.0e30f;
    rec->w68 = 0;
    rec->scale = scale;
    var = owner->variants + variant;
    Scale(&offset, &var->offset, scale);
    func_0EABF0(&rec->pos.x, m->m, &offset.x);
    rec->basis = *m;
    if (color == 0)
        color = *D_0015B710 | 0xFF000000;
    dims.x = size->size * size->dir.x;
    dims.y = size->size * size->dir.y;
    dims.z = size->size * size->dir.z;
    lo = set->angleLo;
    hi = set->angleHi;
    r2 = RandomDir(v);
    t = lo + (hi - lo) * (r2 * 4.656613e-10f);
    cs = cosf(t);
    sn = Sqrt(1.0f - cs * cs);
    if (t < 0.0f)
        sn = -sn;
    func_027D48(rec->motion, D_0017CD40, set->range, &dims, v, sn, cs);
    rec->color = color;
    return &rec->pos;
}
