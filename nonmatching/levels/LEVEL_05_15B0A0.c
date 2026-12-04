/* Local USA REL link with pinned emits 856 of 1012 bytes.
 * The first difference is +0x0.
 * Revisit the local matrix construction once the append ABI is reconciled.
 */
/* Builds a scaled spawn matrix from the source basis and appends the spawned actor. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, translation;
} Matrix;

typedef struct Spawned Spawned;

typedef struct {
    const Matrix *matrix;
    int arg04, arg08;
    char pad0C[8];
    int arg14;
} SpawnInfo;

typedef struct {
    Spawned *entries[7];
    int count;
} SpawnList;

typedef struct {
    char pad00[0x54];
    SpawnInfo *info;
    SpawnList *list;
} Actor;

typedef struct {
    float rightOffset, upOffset, rightScale, upScale;
} SpawnTransform;

extern float sqrtf(float);
extern Spawned *func_16A4F8(int matrixAddress, int arg04, int arg08, int arg14);

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Normalize(Vec4 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.384185791015625e-7f))
        Scale(v, 1.0f / sqrtf(length2));
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

static __inline__ void Offset(Vec4 *out, const Vec4 *v, float scale)
{
    out->x = out->x + v->x * scale;
    out->y = out->y + v->y * scale;
    out->z = out->z + v->z * scale;
}

void func_15B0A0(Actor *obj, const SpawnTransform *transform)
{
    SpawnInfo *info = obj->info;
    SpawnList *list = obj->list;
    const Matrix *source = info->matrix;
    Matrix matrix;
    Spawned *spawned;

    matrix.forward = source->forward;
    matrix.translation = source->translation;
    Normalize(&matrix.forward);
    Cross(&matrix.right, &source->up, &matrix.forward);
    Normalize(&matrix.right);
    Cross(&matrix.up, &matrix.forward, &matrix.right);
    Offset(&matrix.translation, &matrix.forward, 0.5f);
    Offset(&matrix.translation, &source->right, transform->rightOffset);
    Offset(&matrix.translation, &source->up, transform->upOffset);
    Scale(&matrix.right, transform->rightScale);
    Scale(&matrix.up, transform->upScale);

    spawned = func_16A4F8((int)&matrix, info->arg04, info->arg08, info->arg14);
    list->entries[list->count] = spawned;
    ++list->count;
}
