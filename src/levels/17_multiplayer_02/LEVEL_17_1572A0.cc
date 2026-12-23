/* RAC5 role
 * Symbol: func_1572A0
 * Name: SpawnMushroomCloud
 * Kind: descriptive
 * Subsystem: Moby / MushroomCloud
 * Confidence: medium
 * Behavior: Spawns the mushroom cloud object at a point. The object is
 *   scaled by the factor of its descriptor, turned to the default rotation and
 *   lifted by the given height, and gets a random variant. Its record receives
 *   the start and end position, a random speed between two limits, a strength
 *   and a damping value. It then emits smoke, calls an area function at its
 *   position and plays a sound when one is loaded. Nothing happens when the
 *   object class is not loaded.
 * Evidence: The record has the layout that the MushroomCloud update callback
 *   at LEVEL_16:0x15DB00 reads. func_06FE68 creates the object from the entry
 *   with id 0x938AE0D0, func_103708 multiplies its matrix by the 3x3 scale,
 *   func_1586C8 emits smoke and func_073C48 plays the sound at D_001B13FC. The
 *   meaning of the six numbers given to func_012198 is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1572A0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1572A0 */
struct Vec3 {
    float x, y, z;
};

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

struct Matrix3 {
    union {
        float m[3][3];
        struct {
            Vec3 right;
            Vec3 up;
            Vec3 forward;
        };
    };
};

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} EntryTable;

typedef struct {
    char pad00[8];
    float low;
    float high;
    char pad10[0x78 - 0x10];
    float height;
    char pad7C[0x84 - 0x7C];
    float scale;
    char pad88[4];
    float duration;
    char pad90[4];
    float strength;
    int effect;
} Descriptor;

typedef struct {
    Vec3 start;
    Vec3 end;
    Descriptor *descriptor;
    float strength;
    float speed;
    float damping;
    unsigned char active;
} Record;

typedef struct {
    char pad00[0x68];
    unsigned int flags;
} Material;

typedef struct {
    char pad00[0xC];
    Material *material;
} Shape;

typedef struct {
    char pad00[4];
    Shape *shape;
    char pad08[0x34 - 8];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
} Model;

typedef struct {
    float transform[12];
    Vec3 position;
    float position_w;
    Model *model;
    unsigned char index;
    char pad45[0x58 - 0x45];
    Record *record;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
    char pad74[4];
    unsigned char variant;
    unsigned char step;
} Object;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern "C" {
extern Matrix D_001C0100;
extern Vec3 D_001C01C8;
extern EntryTable *D_001A7EA0;
extern Sound *D_001B13FC;

extern int rand(void);
extern Object *func_06FE68(Entry *entry, unsigned int variant, Matrix *transform, int alpha);
extern void func_103708(Object *out, Object *object, Matrix3 *scale);
extern void func_1586C8(Record *record, int effect, int count);
extern void func_012198(Vec3 *position, float a, float b, float c, float d, float e, float f);
extern void func_073C48(Object *object, Sound *sound, int a, int b, int c, int d, int e, int f, float volume, float pitch,
                        float near, float far);

void func_1572A0(Vec3 *point, Descriptor *descriptor);
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001A7EA0->count; i++) {
        if (D_001A7EA0->entries[i].id == id)
            return &D_001A7EA0->entries[i];
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int id, unsigned int variant, Matrix *transform)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_06FE68(entry, variant, transform, 0xFF);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ void ResetRotation(Object *object)
{
    Vec3 position;

    Copy(&position, &object->position);
    CopyTransform(object->transform, (const float *)&D_001C0100);
    Copy(&object->position, &position);
}

static __inline__ float Random(float range)
{
    return range * ((float)rand() * 4.656613e-10f);
}

static __inline__ float RandomBetween(float low, float high)
{
    return low + Random(high - low);
}

void func_1572A0(Vec3 *point, Descriptor *descriptor)
{
    Matrix transform;
    Object *object;
    Record *record;

    transform = D_001C0100;
    Copy((Vec3 *)&transform.position, point);
    object = Spawn(0x938AE0D0, 0x938AE0D0, &transform);
    if (object != 0) {
        Matrix3 scale = { { { { descriptor->scale, 0.0f, 0.0f }, { 0.0f, descriptor->scale, 0.0f }, { 0.0f, 0.0f, descriptor->scale } } } };

        ResetRotation(object);
        func_103708(object, object, &scale);
        object->timer = descriptor->duration;
        object->variant = rand();
        object->step = 0;
        object->model->entries[object->index].shape->material->flags |= 0x40;
        object->flags |= 0x40;
        object->position.y += descriptor->height;
        record = object->record;
        record->start = object->position;
        record->speed = RandomBetween(descriptor->low, descriptor->high);
        record->strength = descriptor->strength;
        record->descriptor = descriptor;
        AddScaled(&record->end, &record->start, &D_001C01C8, descriptor->height);
        record->active = 1;
        record->damping = 0.8f;
        func_1586C8(record, descriptor->effect, 8);
        func_012198(&object->position, 25.0f, 225.0f, 200.0f, 12.0f, 15.0f, 0.9f);
        if (D_001B13FC != 0)
            func_073C48(object, D_001B13FC, 0, 0, 0, 0, 0, 1, D_001B13FC->volume, D_001B13FC->pitch, D_001B13FC->near,
                        D_001B13FC->far);
    }
}
