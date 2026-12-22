/* RAC5 role
 * Symbol: func_0FC5B8
 * Name: DrawModelInstances
 * Kind: descriptive
 * Subsystem: Lightweight models / Draw
 * Confidence: high
 * Behavior: Walks the blocks of instances of a model batch and skips hidden
 *   ones. Each instance matrix is scaled into a local copy, the model centre
 *   is transformed by it, and the resulting sphere is tested against the view.
 *   For a visible instance one 144-byte record is written with the matrix, the
 *   context word, the test result and the inverse length of the third axis,
 *   until the shared record buffer is full. The buffer cursor is advanced and
 *   the records are submitted in one call when there are any.
 * Evidence: func_029CF8 fills a record from a matrix and a position,
 *   func_02AC00 submits a record range for two material slots, and func_060238
 *   compares a sphere with the plane set of the current view. The buffer is
 *   the pair of pointers near the end of D_0017B278.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FC5B8, LEVEL_21.REL + 0x0FC5B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FC5B8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 row[4];
} Matrix;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    Matrix matrix;
    char pad_30[0x1D];
    unsigned char hidden;
    char pad_4E[0x22];
} Instance;

typedef struct Block {
    struct Block *next;
    char pad_04[0x08];
    Instance *instances;
    int count;
} Block;

typedef struct {
    char pad_00[0x0C];
    float radius;
    float scale;
} Bounds;

typedef struct {
    int unk_00;
    Vec3 center;
} Model;

typedef struct {
    char pad_00[0x08];
    Block *blocks;
    char pad_0C[0x10];
    Model *model;
    int style[6];
    Bounds *bounds;
    char pad_3C[0x04];
    float scale;
} Batch;

typedef struct {
    char unk_00[0x90];
} Record;

typedef struct {
    char pad_0000[0x1A9C];
    Record *next;
    Record *limit;
} RecordBuffer;

extern RecordBuffer D_0017B278;
extern int *D_0015B710;

extern float sqrtf(float x);
extern void func_0ECD00(Matrix *out, void *unused, Matrix *in, float x, float y, float z);
extern void func_0EABF0(float *out, float *matrix, float *point);
extern int func_060238(Sphere *sphere);
extern void func_029CF8(Record *record, void *model, void *matrix, void *pos, int style, int visibility, float scale);
extern void func_02AC00(int pass, int records, int count, char *model, int *style, int slot, int flags);

static __inline__ void ScaleMatrix(Matrix *out, Matrix *in, float scale)
{
    func_0ECD00(out, 0, in, scale, scale, scale);
}

static __inline__ float InverseLength(Vec3 *v)
{
    return 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_0FC5B8(Batch *batch)
{
    Record *first;
    Record *record;
    Record *limit;
    Block *block;
    Instance *instance;
    Instance *end;
    Sphere sphere;
    Matrix matrix;
    Model *model;
    int *style;
    Vec3 *center;
    float scale;
    int context;
    int visibility;
    int count;

    first = D_0017B278.next;
    limit = first + (D_0017B278.limit - first);
    record = first;
    model = batch->model;
    style = batch->style;
    center = &model->center;
    scale = batch->scale;
    sphere.radius = batch->bounds->radius * batch->bounds->scale;
    context = *D_0015B710;
    if (record < limit) {
        for (block = batch->blocks; block != 0; block = block->next) {
            instance = block->instances;
            end = instance + block->count;
            for (; instance != end; instance++) {
                if (instance->hidden == 0) {
                    ScaleMatrix(&matrix, &instance->matrix, scale);
                    func_0EABF0(&sphere.center.x, (float *)&matrix, &center->x);
                    visibility = func_060238(&sphere);
                    if (visibility != 0) {
                        float inverse = InverseLength(&matrix.row[2]);

                        func_029CF8(record, model, &matrix, &matrix.row[3], context, visibility, inverse);
                        record++;
                        if (record == limit) {
                            break;
                        }
                    }
                }
            }
        }
        count = record - first;
        D_0017B278.next += count;
        if (count > 0) {
            func_02AC00(0, (int)first, count, (char *)model, style, 0, 0);
        }
    }
}
