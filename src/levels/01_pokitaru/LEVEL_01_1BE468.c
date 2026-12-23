/* RAC5 role
 * Symbol: func_1BE468
 * Name: TMRobotTorsoB_Handler
 * Kind: descriptive
 * Subsystem: Enemies / TMRobot
 * Confidence: high
 * Behavior: Per-frame handler of a robot torso. It copies the position and
 *   one axis of joint 39 into the state and scales the position by the model
 *   scale. In mode 22, once the animation has ended, it plays a sound and,
 *   unless the state is 6, may create an object with the chance given by the
 *   parameters; it then spawns the debris and frees the torso.
 * Evidence: The accepted activation of TMRobotTorsoB installs this handler.
 *   func_08BCC8 returns a joint matrix, func_07CAB8 tests the end of an
 *   animation, func_07C558 creates an object from a library entry, func_1C0B10
 *   spawns debris and func_07C670 frees the object. What the created object
 *   is, is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1BE468; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1BE468 */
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
    int spawn_value;
    char spawn_params[0x34];
    int spawn_kind;
    char pad3C[0x1D];
    unsigned char chance;
} ActorLink;

typedef struct {
    char pad00[0x50];
    Vec3 position;
    char pad5C[4];
    Vec3 basis;
    char pad6C[0xF];
    unsigned char state;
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

extern const BoneMatrix *func_08BCC8(unsigned int index, int enabled);
extern int func_07CAB8(Actor *actor, int mode);
extern void func_0809D0(Actor *actor, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f14, float f18, float f1C, float f20);
extern Actor *func_07C558(SpawnEntry *entry, unsigned int key, Actor *actor, int mask);
extern void func_1BBC10(Actor *spawned, int value, int kind, void *params);
extern void func_1C0B10(Actor *actor, int short_effect);
extern void func_07C670(Actor *actor, int notify);
extern int rand(void);
extern Sound *D_00208E8C;
extern SpawnTable *D_00206D90;

static __inline__ void CopyVector(Vec3 *dest, const Vec3 *src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

static __inline__ void ScaleVector(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ SpawnEntry *FindEntry(SpawnTable *table, unsigned int key)
{
    SpawnEntry *entry;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        entry = &table->entries[i];
        if (entry->key == key) {
            return entry;
        }
    }
    return 0;
}

static __inline__ Actor *Spawn(Actor *actor)
{
    SpawnEntry *entry = FindEntry(D_00206D90, 0x128C157B);

    if (entry == 0) {
        return 0;
    }
    return func_07C558(entry, 0x34965B3D, actor, 0xFF);
}

static __inline__ int RandomBelow(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ unsigned char Chance(int percent)
{
    return RandomBelow(100) <= percent;
}

void func_1BE468(Actor *actor)
{
    ActorState *state = actor->state;
    ActorLink *link = actor->link;
    const BoneMatrix *matrix = func_08BCC8(0x27, 1);
    float scale;

    CopyVector(&state->position, &matrix->position);
    CopyVector(&state->basis, &matrix->basis);
    scale = actor->class_info->variants[actor->variant].model->render_model->scale;
    state->position.x *= scale;
    state->position.y *= scale;
    state->position.z *= scale;

    if (actor->mode == 0x16 && func_07CAB8(actor, 0)) {
        Sound *sound = D_00208E8C;

        if (sound != 0)
            func_0809D0(actor, (int)sound, 0, 0, 0, 0, 0, 1, sound->f14,
                        sound->f18, sound->f1C, sound->f20);

        if (state->state != 6 && link->chance != 0 && Chance(link->chance)) {
            Actor *spawned = Spawn(actor);

            if (spawned != 0)
                func_1BBC10(spawned, link->spawn_value, link->spawn_kind, link->spawn_params);
            func_1C0B10(actor, spawned != 0);
        } else {
            func_1C0B10(actor, 0);
        }
        func_07C670(actor, 1);
    }
}
