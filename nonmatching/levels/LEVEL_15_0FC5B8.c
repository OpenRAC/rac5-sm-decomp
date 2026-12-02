/* USA LEVEL_15.REL [0x0FC5B8, 0x0FC800).
 * Isolated link with gnu-ee-trial-divpad (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_15, LEVEL_21: 584/584 linked bytes, 96 differing words,
 * first differing word +0x4.
 *
 * Retry: Recover signed count lowering before the pointer-capacity branch and the draw-context
 * lifetime across the cull call.
 */

typedef struct Matrix Matrix;
typedef struct DrawRecord DrawRecord;
typedef struct Model Model;
typedef struct Batch Batch;

struct Matrix {
    float v[12];
};

struct DrawRecord {
    char bytes[0x90];
};

typedef struct {
    Matrix transform;
    char pad30[0x1D];
    unsigned char hidden;
    char pad4E[0x22];
} Particle;

struct Batch {
    Batch *next;
    char pad04[8];
    Particle *particles;
    int count;
};

typedef struct {
    char pad00[0xC];
    float radius;
    float radiusScale;
} DrawSettings;

typedef struct {
    char pad00[8];
    Batch *batches;
    char pad0C[0x10];
    Model *model;
    int material[6];
    DrawSettings *settings;
    char pad3C[4];
    float scale;
} Emitter;

typedef struct {
    float position[3];
    float radius;
} Sphere;

typedef struct {
    char pad00[0x1A9C];
    DrawRecord *next;
    char *limit;
} DrawBuffer;

typedef struct {
    int id;
} DrawContext;

extern DrawBuffer D_0017B278;
extern DrawContext *D_0015B710;
extern void func_0ECD00(Matrix *out, void *unused, Matrix *in, float sx, float sy, float sz);
extern void func_0EABF0(float *out, Matrix *matrix, float *point);
extern int func_060238(const Sphere *sphere);
extern void func_029CF8(DrawRecord *out, void *model, void *matrix, void *translation,
                        int context, int mode, float scale);
extern void func_02AC00(int mode, int records, int count, char *model, int *material, int a5, int a6);

void func_0FC5B8(Emitter *emitter)
{
    DrawRecord *first = D_0017B278.next;
    DrawRecord *next = first;
    Model *model = emitter->model;
    int *material = emitter->material;
    float *center = (float *)((char *)model + 4);
    float scale = emitter->scale;
    Sphere sphere;
    DrawRecord *limit = first + (D_0017B278.limit - (char *)first) / (int)sizeof(DrawRecord);
    int context = D_0015B710->id;
    Batch *batch;
    int count;

    sphere.radius = emitter->settings->radius * emitter->settings->radiusScale;
    if (first >= limit)
        return;

    for (batch = emitter->batches; batch != 0; batch = batch->next) {
        Particle *particle = batch->particles;
        Particle *end = particle + batch->count;
        for (; particle != end; ++particle) {
            if (particle->hidden == 0) {
                Matrix matrix;
                int mode;

                func_0ECD00(&matrix, 0, &particle->transform, scale, scale, scale);
                func_0EABF0(sphere.position, &matrix, center);
                mode = func_060238(&sphere);
                if (mode != 0) {
                    float x = matrix.v[6];
                    float y = matrix.v[7];
                    float z = matrix.v[8];
                    float inverse = 1.0f / __builtin_sqrtf(x * x + y * y + z * z);
                    func_029CF8(next, model, &matrix, &matrix.v[9], context, mode, inverse);
                    if (++next == limit)
                        break;
                }
            }
        }
    }
    count = next - first;
    D_0017B278.next += count;
    if (count > 0)
        func_02AC00(0, (int)first, count, (char *)model, material, 0, 0);
}
