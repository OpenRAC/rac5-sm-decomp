/* RAC5 role
 * Symbol: func_1D3800
 * Name: UpdateDetachedTorso
 * Kind: descriptive
 * Subsystem: Moby classes / TMRobotTorsoA
 * Confidence: medium
 * Behavior: Update of a torso without its carrier. Copies the scaled
 *   position and one axis of bone 39 into the state. When the torso was hit it
 *   plays its sound and is destroyed. When it is in state 0x18 and its
 *   animation has ended it plays the sound, with the configured chance spawns
 *   an object of class 0x34965B3D and sets it up, and is destroyed.
 * Evidence: TMRobotTorsoA::activate and the hit reaction of the class store
 *   this body as the update handler. func_08BAE8 is ANIM_GetBoneMatrix,
 *   func_0807B0 plays a sound at an object, func_07C350 creates an object from
 *   a registry entry and func_1D0C70 initializes it. What func_1D6300 does
 *   with its flag is only known from its call after the spawn.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D3800; one complete USA placement
 */

/* LEVEL_03.REL:0x1D3800 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Bone {
    char pad_00[0x10];
    Vec3 up;
    char pad_1C[0x14];
    Vec3 position;
} Bone;

typedef struct Skeleton {
    char pad_00[0x10];
    float scale;
} Skeleton;

typedef struct Mesh {
    char pad_00[0x1C];
    Skeleton *skeleton;
} Mesh;

typedef struct Shape {
    char pad_00[4];
    Mesh *mesh;
    char pad_08[0x2C];
} Shape;

typedef struct Class {
    char pad_00[4];
    Shape *shapes;
} Class;

typedef struct Sound {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Entry {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x1C];
} Entry;

typedef struct Registry {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct Settings {
    char pad_00[0x2C];
    int spawn_value;
    char pad_30[0x10];
    int spawn_kind;
    char pad_44[0xD];
    unsigned char spawn_chance;
    unsigned char spawn_disabled;
} Settings;

typedef struct State {
    char pad_00[0x60];
    Vec3 position;
    Vec3 up;
    char pad_78;
    unsigned char kind;
    char pad_7A[3];
    unsigned char hit;
} State;

struct Object {
    char pad_00[0x40];
    Class *cls;
    unsigned char shape;
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *data;
};

struct O07C670;
extern Sound *D_00221E4C;
extern Registry *D_0021F410;
extern int rand(void);
extern char *func_08BAE8(unsigned int bone, int enabled);
extern void func_1D6300(Object *object, int spawned);
extern void func_0807B0(Object *object, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c,
                        float volume, float pitch, float near, float far);
extern void func_07C468(struct O07C670 *object, int notify);
extern int func_07C8B0(char *object, int slot);
extern Object *func_07C350(Entry *entry, unsigned int key, Object *reference, int flags);
extern void func_1D0C70(Object *spawned, int value, int kind, Settings *settings);

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}


static inline float GetScale(const Object *object)
{
    return object->cls->shapes[object->shape].mesh->skeleton->scale;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_0807B0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline int RandomBelow(int count)
{
    return rand() % count;
}

static inline int RandomChance(int percent)
{
    return RandomBelow(100) <= percent;
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        if (D_0021F410->entries[i].key == key)
            return &D_0021F410->entries[i];
    }
    return 0;
}

static inline Object *Create(unsigned int id, unsigned int key, Object *reference)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07C350(entry, key, reference, 0xFF);
}

void func_1D3800(Object *object)
{
    State *data = object->data;
    Settings *settings = object->settings;
    Bone *bone = (Bone *)func_08BAE8(0x27, 1);
    Object *spawned;
    float scale;

    Copy(&data->position, &bone->position);
    Copy(&data->up, &bone->up);
    scale = GetScale(object);
    data->position.x *= scale;
    data->position.y *= scale;
    data->position.z *= scale;
    if (data->hit) {
        func_1D6300(object, 0);
        PlaySound(object, D_00221E4C);
        func_07C468((struct O07C670 *)object, 0);
    } else if (object->state == 0x18 && func_07C8B0((char *)object, 0)) {
        PlaySound(object, D_00221E4C);
        if (data->kind != 8 && settings->spawn_chance && RandomChance(settings->spawn_chance) && !settings->spawn_disabled) {
            spawned = Create(0x34965B3D, 0x34965B3D, object);
            if (spawned)
                func_1D0C70(spawned, settings->spawn_value, settings->spawn_kind, settings);
            func_1D6300(object, spawned != 0);
        } else {
            func_1D6300(object, 0);
        }
        func_07C468((struct O07C670 *)object, 1);
    }
}
