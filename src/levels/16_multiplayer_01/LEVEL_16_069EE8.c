/* RAC5 role
 * Symbol: func_069EE8
 * Name: DrawBoneSparks
 * Kind: descriptive
 * Subsystem: Effects / Object drawing
 * Confidence: medium
 * Behavior: Draw callback of an object that carries sparks. It first calls
 *   the draw function it has replaced. For each of the two cameras it derives
 *   a chance and a size factor from the distance to the object, limited to a
 *   range. Then it walks over the bones, leaves out disabled or excluded ones,
 *   and for each camera draws sprites of random size at a random point between
 *   a bone and its parent, moved into the world by the object matrix.
 * Evidence: func_06A460 finds the record of the object, whose second word is
 *   called as a function before the sparks are drawn. func_07D260 returns the
 *   bone count, func_07D270 is the named body ANIM_GetBoneMatrix, func_000BF0
 *   is CAMERA_SetCurrentCamera and func_1044F0 multiplies a point by a 4x4
 *   matrix. func_08B300 draws one sprite in a render context from func_089EA8
 *   and is not described; the random frame number that is drawn is not used.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x069EE8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x069EE8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix4 {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
} Matrix4;

typedef struct Skeleton {
    char pad00[0x10];
    float scale;
} Skeleton;

typedef struct Mesh {
    char pad00[0x1C];
    Skeleton *skeleton;
} Mesh;

typedef struct MeshSlot {
    char pad00[4];
    Mesh *mesh;
    char pad08[0x2C];
} MeshSlot;

typedef struct ObjectClass {
    char pad00[4];
    MeshSlot *slots;
} ObjectClass;

typedef struct Object {
    Matrix4 matrix;
    ObjectClass *object_class;
    unsigned char slot;
} Object;

typedef struct SparkSettings {
    unsigned int count;
    float size_min;
    float size_max;
    int color;
    int frame_min;
    int frame_max;
    char pad18[8];
    unsigned int *excluded;
    unsigned int excluded_count;
} SparkSettings;

typedef struct Entry {
    Object *object;
    void (*draw)(Object *object);
    SparkSettings *settings;
    unsigned char *enabled;
} Entry;

extern int D_001A3B40;
extern struct { unsigned int value; } D_001A4444;

extern int rand(void);
extern float sqrtf(float value);
extern Entry *func_06A460(Object *object);
extern unsigned int func_07D260(void);
extern void func_000BF0(int index);
extern Matrix4 *func_000DC0(void);
extern float func_101FE8(float value);
extern Matrix4 *func_07D270(unsigned int index, int remap);
extern Matrix4 *func_07D2A8(unsigned int index, int remap);
extern void func_1044F0(Vec3 *out, Matrix4 *matrix, Vec3 *in);
extern int func_089EA8(int view, int pass);
extern void func_08B300(int context, Vec3 *position, int texture, float width, float height, int color, int flags);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Distance(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(Vec3 *v, Vec3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandInt(int low, int high)
{
    if (high == low)
        return low;
    return low + rand() % (high - low);
}

static __inline__ void SetViewMask(unsigned int mask)
{
    D_001A4444.value = mask;
}

static __inline__ void DrawSprite(Vec3 *position, int texture, float width, float height, int color, int flags)
{
    unsigned int view;

    for (view = 0; view < 2; view++) {
        if (D_001A4444.value & (1 << view))
            func_08B300(func_089EA8(view, 0), position, texture, width, height, color, flags);
    }
}

void func_069EE8(Object *object)
{
    Entry *entry = func_06A460(object);
    SparkSettings *settings;
    unsigned int bone_count;
    unsigned int *excluded;
    unsigned int excluded_count;
    float chance[2];
    float scale[2];
    Vec3 position;
    unsigned int i;

    if (!entry)
        return;
    if (entry->draw)
        entry->draw(object);
    settings = entry->settings;
    bone_count = func_07D260();
    excluded = settings->excluded;
    excluded_count = settings->excluded_count;
    for (i = 0; i < 2; i++) {
        Matrix4 *camera;
        float low;
        float high;

        func_000BF0(i);
        camera = func_000DC0();
        *(chance + i) = (Distance(&camera->position, &object->matrix.position) - 8.0f) * 1.8f;
        low = 30.0f;
        *(chance + i) = *Max(chance + i, &low);
        high = 90.0f;
        *(chance + i) = *Min(chance + i, &high);
        scale[i] = chance[i] > 31.0f ? func_101FE8(chance[i] - 30.0f) : 1.0f;
        chance[i] *= 0.01f;
    }
    {
        unsigned int spark;

        for (spark = 0; spark < settings->count; spark++) {
            unsigned int bone = spark % bone_count;
            float roll;
            unsigned int j;
            unsigned int view;

            if (entry->enabled && !entry->enabled[bone])
                continue;
            roll = (float)rand() * 4.6566123e-10f;
            for (j = 0; j < excluded_count; j++) {
                if (excluded[j] == bone)
                    goto next;
            }
            for (view = 0; view < 2; view++) {
                Matrix4 *matrix;
                Matrix4 *parent;
                float size;
                float width;
                int frame;

                if (roll < chance[view])
                    continue;
                matrix = func_07D270(bone, 0);
                parent = func_07D2A8(bone, 0);
                Subtract(&position, &matrix->position, &parent->position);
                Scale(&position, Random01());
                Add(&position, &parent->position);
                Scale(&position, object->object_class->slots[object->slot].mesh->skeleton->scale);
                func_1044F0(&position, &object->matrix, &position);
                size = Sqrt(Dot(&object->matrix.forward, &object->matrix.forward) * Dot(&matrix->forward, &matrix->forward));
                frame = RandInt(settings->frame_min, settings->frame_max);
                width = RandRange(settings->size_min * size, settings->size_max * size) * scale[view];
                SetViewMask(1 << view);
                DrawSprite(&position, D_001A3B40, width, width, settings->color, 0);
            }
next:;
        }
    }
}
