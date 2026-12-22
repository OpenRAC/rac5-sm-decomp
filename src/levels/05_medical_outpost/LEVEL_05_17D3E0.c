/* RAC5 role
 * Symbol: func_17D3E0
 * Name: Lvl05Controller_activate
 * Kind: inferred
 * Subsystem: Level scripts / Medical Outpost controller
 * Confidence: high
 * Behavior: Activate callback of the level 5 controller. When the
 *   single-instance flag is set, it refuses a second controller and records
 *   the object. It adds the asset base to the references of the configuration
 *   and fails when one is missing or points to an actor without a model. Then
 *   it prepares the optional emitter, clears its state, turns on the swirl
 *   effect with a stored radius, finds the group with id 0x9F59DC34 and looks
 *   up two sounds, and returns 1.
 * Evidence: The class callback table names LEVEL_05 0x17D3E0 as
 *   Lvl05Controller activate. The swirl effect globals keep their symbol
 *   names, func_1259E0 is the sound lookup by signature, and D_001F5E14 is
 *   added to every nonzero reference as in other activate callbacks.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17D3E0; one complete USA placement
 */

/* LEVEL_05.REL:0x17D3E0 */
typedef struct Object Object;

typedef struct {
    char pad00[0x40];
    void *model;
} Actor;

typedef struct {
    Actor *first;
    char *offset_04;
    char *object_id;
    char *offset_0c;
    Actor *second;
    Actor *third;
    char *offset_18;
    char *offset_1c;
    char *offset_20;
    Actor *parts[3];
    char *emitter;
} Config;

struct Object {
    char pad00[0x54];
    Config *config;
    void *state;
};

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Group;

typedef struct {
    char pad00[0x34];
    Group *groups;
    unsigned int count;
} Registry;

typedef struct GDE_Sound GDE_Sound;

extern unsigned char D_001E54EC;
extern char *D_001F5E14;
extern Registry *D_001F5E10;
extern Object *D_001F7694;
extern float D_001F7698;
extern float D_001F769C;
extern GDE_Sound *D_001F76A8;
extern GDE_Sound *D_001F76AC;
extern unsigned int D_001F76B0;
extern Group *D_003829D0;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern float g_RENDEREFFECT_SWIRLY_InnerRadius;

extern void func_081F90(void *owner);
extern void *memset(void *dest, int value, unsigned int len);
extern void func_0036E8(int first, int second, float x, float y);
extern void func_02A888(int id, int enable);
extern GDE_Sound *func_1259E0(unsigned int signature);

static __inline__ int Relocate(char **ref)
{
    if (*ref == 0)
        return 0;
    *ref = D_001F5E14 + (int)*ref;
    return 1;
}

static __inline__ int RelocateActor(Actor **ref)
{
    Actor *actor;

    if (*ref == 0)
        return 0;
    actor = (Actor *)(D_001F5E14 + (int)*ref);
    if (actor->model == 0) {
        *ref = 0;
        return 0;
    }
    *ref = actor;
    return 1;
}

static __inline__ void SetFloat(float *out, float value)
{
    *out = value;
}

static __inline__ Group *FindGroup(unsigned int id)
{
    unsigned int i;
    for (i = 0; i < D_001F5E10->count; i++) {
        if (D_001F5E10->groups[i].id == id)
            return &D_001F5E10->groups[i];
    }
    return 0;
}

int func_17D3E0(Object *object)
{
    Config *config = object->config;
    void *state = object->state;
    unsigned int i;

    if (D_001E54EC != 0) {
        if (D_001F7694 != 0)
            return 0;
        D_001F7694 = object;
    }
    if (!Relocate(&config->offset_04))
        return 0;
    if (!Relocate(&config->offset_0c))
        return 0;
    if (!Relocate(&config->object_id))
        return 0;
    if (!RelocateActor(&config->first))
        return 0;
    if (!RelocateActor(&config->second))
        return 0;
    if (!RelocateActor(&config->third))
        return 0;
    if (!Relocate(&config->offset_18))
        return 0;
    if (!Relocate(&config->offset_1c))
        return 0;
    if (!Relocate(&config->offset_20))
        return 0;
    for (i = 0; i < 3; i++) {
        if (!RelocateActor(&config->parts[i]))
            return 0;
    }
    if (Relocate(&config->emitter))
        func_081F90(config->emitter);
    memset(state, 0, 0x14);
    if (D_001E54EC != 0)
        g_RENDEREFFECT_SWIRLY_Active = 1;
    SetFloat(&g_RENDEREFFECT_SWIRLY_InnerRadius, D_001F7698);
    D_003829D0 = FindGroup(0x9F59DC34);
    if (D_001F76B0 == 0)
        D_001F76B0 = 0;
    func_0036E8(12, 3, D_001F769C, 1.0f);
    func_02A888((int)config->object_id, 1);
    D_001F76A8 = func_1259E0(0xFC17ADFF);
    D_001F76AC = func_1259E0(0x61D218C8);
    return 1;
}
