/* RAC5 role
 * Symbol: func_132990
 * Name: DrawArenaProps
 * Kind: descriptive
 * Subsystem: Giant Clank / Arena drawing
 * Confidence: high
 * Behavior: Draws the props of the space arena. It first adds the arena
 *   lights to the shared light table and keeps their indices. Then it walks
 *   every batch of props with one model, splits it into runs with the same
 *   light index and, for each prop that is not hidden and passes the view
 *   test, writes draw records: the near model below the near limit, the far
 *   model above the far limit, and both in between, where the weaker one is
 *   faded through its colour alpha. Solid records grow from the start of the
 *   two record buffers and blended ones from the end. Each run is submitted as
 *   up to four groups, and at the end the buffer index is swapped for the next
 *   frame.
 * Evidence: The caller LEVEL_15:0x0F7A48 is a draw callback of the Giant
 *   Clank level. func_060200 is the sphere against view test, func_0ECD00
 *   scales a matrix, func_029CF8 fills a 0x90-byte record and func_02AC00
 *   submits a record range of a model with a group flag. The limits, fade base
 *   and fade scale are read from the prop. The name of the level data
 *   structures is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x132990, LEVEL_21.REL + 0x132990; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x132990 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[12];
} Matrix;

typedef struct {
    char data[0x90];
} Record;

typedef struct {
    int first;
    int ids[2];
    char pad0C[0x14];
} LightSet;

typedef struct {
    char pad00[0x24];
    Vec3 pos;
    unsigned char flags;
    char pad31;
    unsigned short light;
    Vec3 center;
    float radius;
    unsigned int color;
    float nearLimit;
    float farLimit;
    float fadeBase;
    float fadeScale;
} Prop;

typedef struct {
    char pad00[0xC];
    char mesh[0x2C];
    float scale;
} Model;

typedef struct {
    Model *model;
    Prop **props;
    int count;
} Batch;

typedef struct {
    Batch *batches;
    int count;
} Layout;

typedef struct {
    char pad000[0xE8];
    int capacity;
    char padEC[0x98];
    int buffer;
    Record *nearRecords[2];
    Record *farRecords[2];
    char pad198[0xC];
    Layout *layout;
    void *lights[0x420];
    unsigned int lightCount;
} Arena;

typedef struct {
    char pad0000[0x1A08];
    void *lights[32];
    int count;
} DrawBuffer;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Camera;

extern unsigned char D_0015DFA4;
extern Arena D_002F3D20;
extern DrawBuffer D_0017B278;

extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern void func_029480(LightSet *set, unsigned int first, unsigned int second, unsigned char state);
extern void func_029468(LightSet *set);
extern Camera *func_000CB0(void);
extern void func_0ECD00(Matrix *out, int zero, Prop *prop, float x, float y, float z);
extern int func_060200(Vec3 *center, float radius);
extern void func_029CF8(Record *record, char *mesh, float *axes, float *pos, unsigned int color, float size, int clip);
extern void func_02AC00(int blend, Record *records, int count, char *mesh, LightSet *set, int distant, int light);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline float Length(const float *v)
{
    return Sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline int AddLight(void *light)
{
    int index;

    if (D_0017B278.count == 32)
        return -1;
    index = D_0017B278.count;
    D_0017B278.lights[index] = light;
    D_0017B278.count++;
    return index;
}

static inline void Scale(Matrix *out, Prop *prop, float scale)
{
    func_0ECD00(out, 0, prop, scale, scale, scale);
}

static inline int IsHidden(const Prop *prop)
{
    return (prop->flags & 1) == 0;
}

static inline unsigned int Channel(unsigned int color, int shift)
{
    return (color >> shift) & 0xFF;
}

static inline unsigned int Alpha(unsigned int color)
{
    return Channel(color, 24);
}

static inline float *Axes(Matrix *matrix)
{
    return matrix->m;
}

static inline void Draw(Record *record, Model *model, Matrix *matrix, unsigned int color, float size, int clip)
{
    func_029CF8(record, model->mesh, Axes(matrix), matrix->m + 9, color, size, clip);
}

static inline unsigned char IsEmpty(int count)
{
    return count == 0;
}

static inline void Submit(int blend, Record *records, int count, Model *model, LightSet *set, int distant, int light)
{
    if (!IsEmpty(count))
        func_02AC00(blend, records, count, model->mesh, set, distant, light);
}

void func_132990(void)
{
    unsigned char lights[32];
    LightSet lightSet;
    Layout *layout;
    unsigned int i;
    unsigned int count;
    Vec3 *eye;
    Record *nearSolid;
    Record *farSolid;
    Record *nearBlend;
    Record *farBlend;
    Batch *batch;
    Batch *lastBatch;

    if (D_0015DFA4 == 0)
        return;
    layout = D_002F3D20.layout;
    memset(lights, 0, 32);
    count = D_002F3D20.lightCount;
    for (i = 0; i != count; i++)
        lights[i] = AddLight(D_002F3D20.lights[i]);
    func_029480(&lightSet, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    func_029468(&lightSet);
    eye = &func_000CB0()->pos;
    nearSolid = D_002F3D20.nearRecords[D_002F3D20.buffer];
    farSolid = D_002F3D20.farRecords[D_002F3D20.buffer];
    nearBlend = nearSolid + D_002F3D20.capacity;
    farBlend = farSolid + D_002F3D20.capacity;
    batch = layout->batches;
    lastBatch = batch + layout->count;
    for (; batch != lastBatch; batch++) {
        Model *model = batch->model;
        Prop **it = batch->props;
        Prop **end = it + batch->count;
        float scale = model->scale;

        while (it != end) {
            LightSet *set = &lightSet;
            int light = lights[(*it)->light];
            Record *firstNear = nearSolid;
            Record *firstFar = farSolid;
            Record *lastNear = nearBlend;
            Record *lastFar = farBlend;

            while (it != end) {
                Prop *prop = *it;

                if (lights[prop->light] != light)
                    break;
                if (!IsHidden(prop)) {
                    Matrix matrix;
                    Vec3 center;
                    int clip;

                    Scale(&matrix, prop, scale);
                    Add(&center, &prop->pos, &prop->center);
                    clip = func_060200(&center, prop->radius);
                    if (clip != 0) {
                        float distance = DistanceSquared(eye, &prop->pos);
                        unsigned int color = prop->color;
                        unsigned int alpha = Alpha(color);
                        float size = 1.0f / Length(matrix.m + 6);

                        if (distance < prop->nearLimit) {
                            if (alpha < 255) {
                                nearBlend--;
                                Draw(nearBlend, model, &matrix, color, size, clip);
                            } else {
                                Draw(nearSolid, model, &matrix, color, size, clip);
                                nearSolid++;
                            }
                        } else if (distance > prop->farLimit) {
                            if (alpha < 255) {
                                farBlend--;
                                Draw(farBlend, model, &matrix, color, size, clip);
                            } else {
                                Draw(farSolid, model, &matrix, color, size, clip);
                                farSolid++;
                            }
                        } else {
                            float fade = prop->fadeBase + prop->fadeScale * Sqrt(distance);
                            unsigned int faded;

                            if (fade > 0.0f) {
                                faded = (color & 0xFFFFFF) | ((int)((float)alpha * (1.0f - fade)) << 24);
                                farBlend--;
                                Draw(farBlend, model, &matrix, faded, size, clip);
                                Draw(nearSolid, model, &matrix, color, size, clip);
                                nearSolid++;
                            } else {
                                Draw(farSolid, model, &matrix, color, size, clip);
                                farSolid++;
                                faded = (color & 0xFFFFFF) | ((int)((float)alpha * (fade + 1.0f)) << 24);
                                nearBlend--;
                                Draw(nearBlend, model, &matrix, faded, size, clip);
                            }
                        }
                    }
                }
                it++;
            }
            Submit(0, firstFar, farSolid - firstFar, model, set, 1, light);
            Submit(0, firstNear, nearSolid - firstNear, model, set, 0, light);
            Submit(1, farBlend, lastFar - farBlend, model, set, 1, light);
            Submit(1, nearBlend, lastNear - nearBlend, model, set, 0, light);
        }
    }
    D_002F3D20.buffer ^= 1;
}
