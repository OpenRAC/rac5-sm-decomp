/* RAC5 role
 * Symbol: func_152408
 * Name: CreateElectricExplosion
 * Kind: descriptive
 * Subsystem: Effects / Electric explosion
 * Confidence: high
 * Behavior: Creates the object of an electric explosion at a point, stores
 *   the given index in its state and builds its rays. It then emits a flash
 *   with a glow, two puffs of smoke with a glow each and one large soft sprite
 *   between the explosion and the camera, all with a random rotation, and a
 *   cone of 20 streaks towards the camera. It returns the object, or 0 when
 *   the class record is missing or no object could be created.
 * Evidence: The class record with key 0x1A4357EB is looked up in D_001D7A10
 *   and passed to func_076C50; func_151DA0 builds the rays, func_090580
 *   allocates the sprites and func_0F4D78 the streaks. The same function in
 *   OpenRAC/rac-sac-decomp is named electricXplo_Create. The first parameter
 *   is passed by the caller but not read.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1536D8
 */

/* LEVEL_24.REL:0x1536D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x24];
    unsigned int key;           /* 0x24 */
    char pad_28[0x44 - 0x28];
} ClassRecord;                  /* 0x44 */

typedef struct {
    char pad_00[0x34];
    ClassRecord *records;       /* 0x34 */
    unsigned int count;         /* 0x38 */
} ClassTable;

typedef struct {
    char pad_00[0x140];
    int index;                  /* 0x140 */
} ExplosionVars;

typedef struct {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    ExplosionVars *params;      /* 0x58 */
} Moby;

typedef struct {
    VEC3 pos;                   /* 0x00 */
    VEC3 vel;                   /* 0x0C */
    float size;                 /* 0x18 */
    float unk_1C;               /* 0x1C */
    float life;                 /* 0x20 */
    float fadeTime;             /* 0x24 */
    float fadeRate;             /* 0x28 */
    float cosA;                 /* 0x2C */
    float sinA;                 /* 0x30 */
    float sinStep;              /* 0x34 */
    float cosStep;              /* 0x38 */
    float growth;               /* 0x3C */
    unsigned int color;         /* 0x40 */
    float unk_44;               /* 0x44 */
    float unk_48;               /* 0x48 */
    int unk_4C;                 /* 0x4C */
} SpriteParticle;

typedef struct STREAK_Config STREAK_Config;

typedef struct {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const STREAK_Config *config;    /* 0x24 */
} STREAK_ConeEmitter;

extern ClassTable *D_001D7A10;
extern MATRIX4 D_001E8B40;
extern VEC3 D_001E8BF8;
extern int D_001D858C;
extern int D_001D8590;
extern int D_001D8594;
extern int D_001D8598;
extern int D_001D859C;
extern int D_001D85A0;
extern const STREAK_Config D_001EF858;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern MATRIX4 *func_000FE0(void);
extern void func_000E08(int index);
extern Moby *func_076C50(ClassRecord *record, unsigned int key, MATRIX4 *matrix, int flags);
extern void *func_090580(int *count, int system, int wanted);
extern void func_151DA0(Moby *moby);
extern void func_0F4D78(int system, STREAK_ConeEmitter *emitter, int wanted, float age, float step);

static __inline__ ClassRecord *FindClass(ClassTable *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->records[i].key == key)
            return &table->records[i];
    }
    return 0;
}

static __inline__ Moby *Spawn(unsigned int key, MATRIX4 *matrix)
{
    ClassRecord *record = FindClass(D_001D7A10, key);

    if (record == 0)
        return 0;
    return func_076C50(record, 0, matrix, 0xFF);
}

static __inline__ MATRIX4 *CamBasis(void)
{
    if (func_000FE0() != 0)
        return func_000FE0();
    return &D_001E8B40;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add3(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale3(VEC4 *out, const VEC4 *a, float k)
{
    out->x = a->x * k;
    out->y = a->y * k;
    out->z = a->z * k;
}

static __inline__ int Normalize3(VEC4 *out, const VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 2.384185791015625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = v->x * inv;
    out->y = v->y * inv;
    out->z = v->z * inv;
    return 1;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* The cosine and the sine of an angle between -pi and pi. */
static __inline__ void CosSin(float *cosine, float *sine, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

/* A sprite at rest. */
static __inline__ void InitSprite(SpriteParticle *p, const VEC4 *pos, float size,
    float life, float fadeTime, float growth, unsigned int color)
{
    Copy3(&p->pos, (const VEC3 *)pos);
    Copy3(&p->vel, &D_001E8BF8);
    p->size = size;
    p->unk_1C = 0.0f;
    p->life = life;
    p->fadeTime = fadeTime;
    p->growth = growth;
    p->color = color;
    p->unk_44 = 0.0f;
    p->unk_48 = 0.0f;
    p->unk_4C = 0;
    p->fadeRate = 255.0f / fadeTime;
}

/* A random value between low and high. */
static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.6566128730773926e-10f * range + low;
}

/* One puff of smoke, with a glow a step nearer to the camera. */
#define EMIT_SMOKE() \
    { \
        p = func_090580(&count, D_001D8594, 1); \
        if (p != 0) { \
            InitSprite(p, &nearPos, 0.4f, 16.667f, 12.500249f, 0.075f, 0xFFFF4040); \
            CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f)); \
            CosSin(&p->cosStep, &p->sinStep, (0.10000000894069672f * STEP)); \
            if (D_001D8590 >= 0) { \
                int glowCount; \
                Add3(&nearPos, &nearPos, &dir); \
                p = func_090580(&glowCount, D_001D8598, 1); \
                if (p != 0) { \
                    InitSprite(p, &farPos, 0.2f, 16.667f, 12.500249f, 0.075f, 0xFFFFFFFF); \
                    CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f)); \
                    CosSin(&p->cosStep, &p->sinStep, -(0.10000000894069672f * STEP)); \
                } \
            } \
        } \
    }

Moby *func_152408(Moby *owner, const VEC3 *pos, int index)
{
    MATRIX4 matrix;
    Moby *moby;
    const MATRIX4 *cam;
    SpriteParticle *p;
    VEC4 dir;
    VEC4 nearPos;
    VEC4 farPos;

    matrix.row[2].x = D_001E8B40.row[2].x;
    matrix.row[2].y = D_001E8B40.row[2].y;
    matrix.row[2].z = D_001E8B40.row[2].z;
    matrix.row[2].w = D_001E8B40.row[2].w;
    matrix.row[0].x = D_001E8B40.row[0].x;
    matrix.row[0].y = D_001E8B40.row[0].y;
    matrix.row[0].z = D_001E8B40.row[0].z;
    matrix.row[0].w = D_001E8B40.row[0].w;
    matrix.row[1].x = D_001E8B40.row[1].x;
    matrix.row[1].y = D_001E8B40.row[1].y;
    matrix.row[1].z = D_001E8B40.row[1].z;
    matrix.row[1].w = D_001E8B40.row[1].w;
    matrix.row[3].w = D_001E8B40.row[3].w;
    matrix.row[3].x = pos->x;
    matrix.row[3].y = pos->y;
    matrix.row[3].z = pos->z;
    moby = Spawn(0x1A4357EB, &matrix);
    if (moby == 0)
        return 0;
    moby->params->index = index;
    func_000E08(index);
    func_151DA0(moby);

    cam = CamBasis();
    if (D_001D858C >= 0) {
        int count;

        p = func_090580(&count, D_001D858C, 1);
        if (p != 0) {
            Sub3(&dir, &cam->row[3], &moby->pos);
            Scale3(&dir, &dir, 0.1f);
            Add3(&nearPos, &moby->pos, &dir);
            Add3(&farPos, &nearPos, &dir);
            InitSprite(p, &nearPos, 0.4f, (6.000119209289551f / STEP), (5.0000996589660645f / STEP), 0.4f, 0xFFFF4040);
            CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f));
            CosSin(&p->cosStep, &p->sinStep, (0.10000000894069672f * STEP));
            if (D_001D8590 >= 0) {
                int glowCount;

                p = func_090580(&glowCount, D_001D8590, 1);
                if (p != 0) {
                    InitSprite(p, &farPos, 0.2f, (6.000119209289551f / STEP), (5.0000996589660645f / STEP), 0.4f, 0xFFFFFFFF);
                    CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f));
                    CosSin(&p->cosStep, &p->sinStep, 0.2f);
                }
            }
            EMIT_SMOKE();
            EMIT_SMOKE();
            p = func_090580(&count, D_001D859C, 1);
            if (p != 0) {
                InitSprite(p, &farPos, 0.1f, 16.667f, 12.500249f, 0.05f, 0xFFFFFFFF);
                CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f));
                CosSin(&p->cosStep, &p->sinStep, (0.10000000894069672f * STEP));
            }
        }
    }
    if (D_001D85A0 >= 0) {
        STREAK_ConeEmitter emitter;

        Sub3(&dir, &cam->row[3], &moby->pos);
        Normalize3(&dir, &dir);
        Scale3(&nearPos, &dir, 0.2f);
        Add3(&nearPos, &moby->pos, &nearPos);
        Copy3(&emitter.center, (const VEC3 *)&nearPos);
        emitter.radius0 = 0.5f;
        emitter.radius1 = 0.55f;
        Copy3(&emitter.axis, (const VEC3 *)&dir);
        emitter.minCosine = 0.1f;
        emitter.config = &D_001EF858;
        func_0F4D78(D_001D85A0, &emitter, 20, 0.0f, 0.0f);
    }
    return moby;
}
