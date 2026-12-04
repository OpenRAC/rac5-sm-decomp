/* Kalidon actor callback: update bone vectors and handle both actor shutdown paths. */

typedef struct Actor Actor;
typedef struct Voice Voice;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x10];
    Vec3 basis;
    char pad1C[0x14];
    Vec3 position;
} BoneMatrix;

typedef struct {
    char pad00[0x10];
    float scale;
    unsigned char chance;
} ModelScale;

typedef struct {
    char pad00[0x1C];
    const ModelScale *render_model;
} ModelRef;

typedef struct {
    char pad00[4];
    const ModelRef *model;
    char pad08[0x2C];
} Variant;

typedef struct {
    char pad00[4];
    const Variant *variants;
} ActorClass;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} SpawnEntry;

typedef struct {
    char pad00[0x34];
    SpawnEntry *entries;
    unsigned int count;
} SpawnTable;

typedef struct {
    char pad00[0x2C];
    int spawn_value;
    char pad30[0x10];
    int spawn_kind;
    char pad44[0xD];
    unsigned char chance;
    unsigned char suppress_spawn;
} ActorLink;

typedef struct {
    char pad00[0x60];
    Vec3 position;
    Vec3 basis;
    char pad78;
    unsigned char state;
    char pad7A[3];
    unsigned char alternate;
} ActorState;

struct Actor {
    char pad00[0x40];
    const ActorClass *class_info;
    unsigned char variant;
    unsigned char mode;
    char pad46[0xE];
    ActorLink *link;
    ActorState *state;
};

extern const BoneMatrix *func_08BAE8(unsigned int index, int enabled);
extern int func_07C8B0(Actor *actor, int mode);
extern void func_0807B0(Actor *actor, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f14, float f18, float f1C, float f20);
extern Actor *func_07C350(SpawnEntry *entry, unsigned int key, Actor *actor, int mask);
extern void func_1D0C70(Actor *spawned, int value, int kind, ActorLink *link);
extern void func_1D6300(Actor *actor, int short_effect);
extern void func_07C468(Actor *actor, int notify);
extern int rand(void);
extern Sound *D_00221E4C;
extern SpawnTable *D_0021F410;

static __inline__ void copy_vector(Vec3 *dest, const Vec3 *src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

static __inline__ SpawnEntry *find_spawn_entry(SpawnTable *table, unsigned int key)
{
    unsigned int i;
    unsigned int count = table->count;
    SpawnEntry *entry;

    if (count == 0)
        return 0;
    entry = table->entries;

    for (i = 0; i < count; ++i, ++entry) {
        if (entry->key == key)
            return entry;
    }
    return 0;
}

void func_1D3800(Actor *actor)
{
    ActorState *state = actor->state;
    ActorLink *link = actor->link;
    const BoneMatrix *matrix = func_08BAE8(0x27, 1);
    float scale;
    unsigned char chance;

    copy_vector(&state->position, &matrix->position);
    copy_vector(&state->basis, &matrix->basis);
    scale = actor->class_info->variants[actor->variant].model->render_model->scale;
    state->position.z *= scale;
    state->position.x *= scale;
    state->position.y *= scale;

    if (state->alternate != 0) {
        Sound *sound;

        func_1D6300(actor, 0);
        sound = D_00221E4C;
        if (sound != 0)
            func_0807B0(actor, (int)sound, 0, 0, 0, 0, 0, 1, sound->f14,
                        sound->f18, sound->f1C, sound->f20);
        func_07C468(actor, 0);
    } else if (actor->mode == 0x18 && func_07C8B0(actor, 0)) {
        Sound *sound = D_00221E4C;

        if (sound != 0)
            func_0807B0(actor, (int)sound, 0, 0, 0, 0, 0, 1, sound->f14,
                        sound->f18, sound->f1C, sound->f20);

        if (state->state != 8 && (chance = link->chance) != 0 &&
            rand() % 100 <= chance && link->suppress_spawn == 0) {
            SpawnEntry *entry = find_spawn_entry(D_0021F410, 0x34965B3D);
            Actor *spawned = 0;

            if (entry != 0)
                spawned = func_07C350(entry, 0x34965B3D, actor, 0xFF);
            if (spawned != 0)
                func_1D0C70(spawned, link->spawn_value, link->spawn_kind, link);
            func_1D6300(actor, spawned != 0);
        } else {
            func_1D6300(actor, 0);
        }
        func_07C468(actor, 1);
    }
}
