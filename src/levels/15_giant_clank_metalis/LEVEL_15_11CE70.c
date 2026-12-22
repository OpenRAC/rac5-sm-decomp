/* RAC5 role
 * Symbol: func_11CE70
 * Name: DrawModelParticles
 * Kind: descriptive
 * Subsystem: Effects / Model particles
 * Confidence: medium
 * Behavior: Draws the particles of an emitter as copies of one model. For
 *   each particle of each block it computes a size limited by its life, builds
 *   a basis from its own rotation and an offset along the emitter's velocity,
 *   and tests the resulting bounding sphere. A visible particle adds one
 *   record to the shared pool until the pool is full. The pool position then
 *   advances and func_02AC00 receives the new records.
 * Evidence: func_060238 receives a center and a radius and its result is
 *   used as a drawing parameter, func_0EABF0 is VEC_MulMat4Vec3, and the
 *   records are 144 bytes long, taken from D_0017B278. The meaning of the
 *   shade value stored in each particle is still unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11CE70, LEVEL_21.REL + 0x11CE70; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11CE70 */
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
    Vec3 row[4];
} Matrix43;

typedef struct {
    float basis[12];
    char pad_30[0x30];
    float life;
    float weight;
    float shade;
    char pad_6C[0x18];
} Particle;

typedef struct ParticleBlock ParticleBlock;

struct ParticleBlock {
    ParticleBlock *next;
    char pad_04[8];
    Particle *particles;
    int count;
};

typedef struct {
    char pad_00[8];
    ParticleBlock *blocks;
    char pad_0C[0x10];
    char model[4];
    Vec4 bound;
    char pad_30[0x18];
    float scale;
    char pad_4C[0x80];
    char material[0x20];
    Vec3 velocity;
    char pad_F8[0x1C];
    float fade;
} Emitter;

typedef struct {
    char data[0x90];
} ModelRecord;

typedef struct {
    char pad_00[0x1A9C];
    ModelRecord *next;
    ModelRecord *end;
} RecordPool;

extern RecordPool D_0017B278;
extern int *D_0015B710;
extern char D_002A8B5C[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern float func_130100(char *curve, char *query);
extern void func_0EC9F8(Matrix43 *destination, void *unused, const float *source, float x, float y, float z);
extern void func_0ECE10(int flag, Matrix43 *m, float x, float y, float z);
extern void func_0EABF0(Vec4 *out, Matrix43 *m, Vec3 *v);
extern int func_060238(Vec4 *sphere);
extern void func_029CF8(ModelRecord *record, char *model, Matrix43 *m, Vec3 *position, int color, int clip, float inverse);
extern void func_02AC00(int pass, ModelRecord *records, int count, char *model, char *material, int a5, int a6);

static __inline__ void Scale(Vec3 *d, float scale, Vec3 *s)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static __inline__ void ScaleCenter(Vec3 *d, float scale, Vec4 *s)
{
    float x;
    float y;
    float z;

    x = scale * s->x;
    y = scale * s->y;
    z = scale * s->z;
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Min(float a, float b)
{
    return ((a + b) - fabsf(a - b)) * 0.5f;
}

static __inline__ void PlaceModel(Matrix43 *m, Particle *particle, Vec3 *offset, float size)
{
    func_0EC9F8(m, 0, particle->basis, offset->x, offset->y, offset->z);
    func_0ECE10(0, m, size, size, size);
}

void func_11CE70(Emitter *emitter)
{
    Vec3 center;
    Vec3 offset;
    Matrix43 m;
    Vec4 sphere;
    float scale;
    float radius;
    Vec4 *bound;
    float shade;
    float weight;
    float size;
    char *model;
    char *material;
    int color;
    ModelRecord *first;
    ModelRecord *record;
    ModelRecord *end;
    ParticleBlock *block;
    Particle *particle;
    Particle *last;
    float inverse;
    int clip;
    int used;

    model = emitter->model;
    material = emitter->material;
    scale = emitter->scale;
    bound = &emitter->bound;
    ScaleCenter(&center, 1.0f / scale, bound);
    radius = bound->w;
    shade = func_130100(D_002A8B5C, D_002A8B5C + 0xC);
    first = D_0017B278.next;
    color = *D_0015B710;
    end = first + (D_0017B278.end - first);
    record = first;
    if (record >= end)
        return;
    for (block = emitter->blocks; block != 0; block = block->next) {
        particle = block->particles;
        last = particle + block->count;
        for (; particle != last; particle++) {
            weight = particle->weight * Min(1.0f, particle->life * emitter->fade);
            size = weight * scale;
            Scale(&offset, -weight, &emitter->velocity);
            PlaceModel(&m, particle, &offset, size);
            func_0EABF0(&sphere, &m, &center);
            sphere.w = weight * radius;
            clip = func_060238(&sphere);
            if (clip != 0) {
                inverse = 1.0f / Length(&m.row[2]);
                particle->shade = shade;
                func_029CF8(record, model, &m, &m.row[3], color, clip, inverse);
                record++;
                if (record == end)
                    break;
            }
        }
    }
    used = record - first;
    D_0017B278.next += used;
    if (used > 0)
        func_02AC00(0, first, used, model, material, 0, 0);
}
