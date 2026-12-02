/* USA LEVEL_01.REL [0x1BBC10, 0x1BBE54), object setup and proxy registration.
 * Pinned GNU EE -O2 -G0 links 572 of 580 bytes in Pokitaru, with
 * 123 differing words from +0x04. Reopen with cross-caller evidence for
 * the compact endpoint records and the dispatch pointer's local binding. */
typedef struct Object Object;
typedef struct SpawnConfig SpawnConfig;
typedef struct Model Model;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Object *);
} UpdateDispatch;

typedef struct {
    char pad_00[0xC];
    unsigned int has_0C, has_10, has_14;
    char pad_18[0x1C];
} ModelEntry;

struct Model {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char category;
};

typedef struct {
    char pad_00[0x10];
    Vec3 direction;
} SpawnDirection;

struct SpawnConfig {
    char pad_00[0x10];
    Vec3 direction;
    char pad_1C[0x10];
    Object *table_owner;
    char pad_30[4];
    void *resource;
};

typedef struct {
    unsigned short index;
    unsigned char kind, far;
    Object *source;
    Vec3 start, end;
    unsigned char extent_mode;
    char pad_21;
    unsigned short options;
} Segment;

typedef struct {
    Segment segment;
    char pad_24[0xC];
    float position_fields[4];
    char pad_40[4];
    Vec3 local_direction;
    char pad_50[0x10];
    unsigned char activation_result;
    char pad_61[2];
    unsigned char ticks;
} ObjectState;

struct Object {
    float transform[4][4];
    Model *model;
    unsigned char model_index;
    char pad_45[3];
    UpdateDispatch *dispatch;
    char pad_4C[8];
    SpawnConfig *config;
    ObjectState *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_0022F6F8[];
extern Vec3 D_002289F0;
extern void func_1BB940(Object *);
extern void func_1BADE0(Object *, int);
extern int func_16CDE8(Object *, Object *, int, float, float);
extern int func_02F930(unsigned char *, void *);
extern void func_0133E8(Segment *, Object *, int, int);
extern void func_095270(Pool *, Segment *, Vec3 *, Vec3 *, unsigned int);
extern void func_125D40(Vec3 *, float (*)[4], Vec3 *);

void func_1BBC10(Object *object, Object *table_owner, void *resource,
                 const SpawnDirection *initial)
{
    ObjectState *state = object->state;
    SpawnConfig *config = object->config;
    Segment *segment = &state->segment;
    Object *source;
    ModelEntry *model_entry;
    Vec3 start, end;
    unsigned int flags;
    unsigned int options;
    int far;

    state->position_fields[0] = object->transform[3][0];
    state->position_fields[1] = object->transform[3][2];
    state->position_fields[3] = object->transform[2][2];
    state->position_fields[2] = object->transform[2][0];
    state->ticks = 15;
    object->dispatch->update = func_1BB940;
    func_1BADE0(object, 6);

    config->table_owner = table_owner;
    config->resource = resource;
    config->direction.x = initial->direction.x;
    config->direction.y = initial->direction.y;
    config->direction.z = initial->direction.z;
    object->flags &= ~0x20U;
    object->flags &= ~0x10U;
    state->activation_result = func_16CDE8(config->table_owner, object,
                                          (int)config, 0.7f, 1.2f);
    func_02F930((unsigned char *)config, object);
    func_0133E8(segment, object, 0, 0x1010);

    source = segment->source;
    start.x = segment->start.x + source->transform[3][0];
    start.y = segment->start.y + source->transform[3][1];
    start.z = segment->start.z + source->transform[3][2];
    end.x = segment->end.x + source->transform[3][0];
    end.y = segment->end.y + source->transform[3][1];
    end.z = segment->end.z + source->transform[3][2];

    model_entry = &source->model->entries[source->model_index];
    flags = source->flags;
    options = (flags & 0x1420U) | 1;
    if (model_entry->has_0C)
        options |= 0x80;
    if (model_entry->has_10)
        options |= 0x100;
    if (model_entry->has_14)
        options |= 0x200;
    if (source->model->category == 1)
        options |= 0x800;
    if ((flags >> 3) & 1)
        options |= 0x400;
    far = segment->extent_mode;
    segment->far = far;
    func_095270(&D_0022F6F8[far], segment, &start, &end, options | segment->options);
    func_125D40(&state->local_direction, object->transform, &D_002289F0);
}
