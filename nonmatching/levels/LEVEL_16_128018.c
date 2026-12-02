/* USA LEVEL_16.REL 0x128018, 788-byte body.
 * Measured pinned links 736 bytes with 193 differing words.
 * The first differing byte is at +0x0.
 * Recover the object-pool and resource helper forms. Review the twelve single-player placements for a shared implementation and a verified strength source.
 */
typedef struct Obj Obj;
typedef struct State State;
typedef struct Owner Owner;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int scaleMode;
    float strength;
    int mode, variant;
} Reaction;

typedef int (*ModelReaction)(Obj *obj, int mode, int variant,
                             Vec3 *position, Vec4 *direction, Obj *source,
                             float strength);

typedef struct {
    char padding00[0x28];
    float scale;
    char padding2c[8];
} ModelEntry;

typedef struct {
    char padding00[4];
    ModelEntry *entries;
    char padding08[0x18];
    ModelReaction react;
    unsigned int key;
} Model;

struct State {
    Owner *owner;
    Obj *target, *replacement;
    Vec4 offset;
};

struct Obj {
    char padding00[0x10];
    Vec3 up;
    char padding1c[0x14];
    Vec3 position;
    char padding3c[4];
    Model *model;
    unsigned char modelIndex;
    char padding45[0x13];
    State *data;
    char padding5c[8];
    unsigned int flags, at68;
    char padding6c[0x14];
};

typedef struct {
    char padding00[0x24];
    unsigned int key;
    char padding28[0x1c];
} Resource;

typedef struct {
    char padding00[0x34];
    Resource *entries;
    unsigned int count;
} ResourceList;

extern Obj *D_001BD50C, *D_001BD510;
extern ResourceList *D_001B48A0;
extern Reaction D_001CDC28[];
extern float D_001E0630;
extern int func_013A98(Vec3 *origin, float *out, int checkGround,
                        int group, int flags, float distance);
extern float func_126108(Obj *obj);
extern Obj *func_06F830(Resource *resource, unsigned int key, Obj *parent,
                        int flags);

static inline Resource *findResource(unsigned int key)
{
    unsigned int i;
    Resource *entry;
    unsigned int count = D_001B48A0->count;

    if (count) {
        entry = D_001B48A0->entries;
        for (i = 0; i < count; ++i, ++entry) {
            if (entry->key == key)
                return entry;
        }
    }
    return 0;
}

int func_128018(Obj *target, Obj *replacement, unsigned int value)
{
    Obj *entry, *spawn;
    State *data;
    Owner *owner;
    Resource *resource;
    unsigned int key;
    float scale;

    if (!target || (target->flags & 8U) || !target->model->react)
        return 0;
    key = target->model->key;
    if (key == 0x6de6bc38U || key == 0xb132d54aU || key == 0x131380acU ||
        key == 0xb9cdb17cU || key == 0xeb86864bU)
        return 0;
    if (!func_013A98(&target->position, 0, 1, 0x38, 0, 0.2f))
        return 0;

    for (entry = D_001BD50C; entry != D_001BD510; ++entry) {
        data = entry->data;
        if (data->target == target) {
            if (!data->replacement || (data->replacement->flags & 0xfU) != 1U) {
                data->replacement = replacement;
                return 0;
            } else {
                float proposed = func_126108(replacement);
                float current = func_126108(data->replacement);
                if (current <= proposed) {
                    data->replacement = replacement;
                    return 0;
                }
            }
        }
    }

    resource = findResource(0x355e8368U);
    if (!resource)
        return 0;
    spawn = func_06F830(resource, 0x355e8368U, target, 0xff);
    if (!spawn)
        return 0;

    owner = replacement->data->owner;
    data = spawn->data;
    data->target = target;
    data->replacement = replacement;
    data->owner = owner;
    spawn->at68 = value;
    spawn->flags |= 0x80U;
    scale = target->model->entries[target->modelIndex].scale;
    spawn->up.x *= scale;
    spawn->up.y *= scale;
    spawn->up.z *= scale;
    data->offset.x = spawn->position.x - target->position.x;
    data->offset.y = spawn->position.y - target->position.y;
    data->offset.z = spawn->position.z - target->position.z;
    data->offset.w = 0.0f;

    target = data->target;
    if (target->model->react) {
        Reaction *reaction = &D_001CDC28[0x13];
        float strength = reaction->strength;
        if (reaction->scaleMode > 0 && reaction->scaleMode < 3)
            strength = D_001E0630 * strength;
        target->model->react(target, reaction->mode, reaction->variant,
                             &spawn->position, &data->offset, spawn, strength);
    }
    return 1;
}
