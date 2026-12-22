/* RAC5 role
 * Symbol: func_199A08
 * Name: SwitchSurvivalArea
 * Kind: descriptive
 * Subsystem: Survival mode / Areas
 * Confidence: high
 * Behavior: Switches the devices of one survival area on or off. It walks
 *   the objects of eight device classes: bot ports, ground tiles, trapezes,
 *   walls, reverse pads, bot teleports, background tiles and the bot spawner.
 *   Every object that belongs to the owner receives the new state. When
 *   switching on, the bot ports are also collected in a list. The spawner is
 *   kept with its delay of at least 1.5 seconds in frames and a bot count of
 *   at least one. When switching off, all active survival bots are removed as
 *   well.
 * Evidence: The class ids are those of SurvivalBotPort, SurvivalGround,
 *   SurvivalTrapeze, SurvivalWall, SurvivalReversePad, SurvivalBotTeleport,
 *   SurvivalBGTile, SurvivalBotSpawner and SurvivalBot in the class callback
 *   table. D_002201B0 holds the class list with 0x44-byte entries. func_07FAE8
 *   tears down an active object.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x199A08; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x199A08 */
typedef struct {
    char pad_00[0x64];
    int flags;
    char pad_68[0x18];
} Object;

typedef struct {
    char pad_00[0xC];
    Object *objects;
    char pad_10[0x14];
    unsigned int id;
    char pad_28[8];
    int count;
    char pad_34[0x10];
} Class;

typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int class_count;
} Scene;

typedef struct {
    char pad_00[8];
    Object *linked[10];
    Object *effect;
    char pad_34[0xC];
    float duration;
    char pad_44[4];
    unsigned int linked_count;
    unsigned char effect_count;
} State;

typedef struct {
    char pad_00[0x58];
    State *state;
} Owner;

typedef struct {
    unsigned char value;
} Count;

extern Scene *D_002201B0;

extern int func_1C66F0(Object *object, Owner *owner);
extern void func_1C6568(Object *object, int enabled);
extern int func_1C8258(Object *object, Owner *owner);
extern void func_1C80D8(Object *object, int enabled);
extern int func_1C87F0(Object *object, Owner *owner);
extern void func_1C8678(Object *object, int enabled);
extern int func_1C8D28(Object *object, Owner *owner);
extern void func_1C8BB0(Object *object, int enabled);
extern int func_1C8560(Object *object, Owner *owner);
extern void func_1C83E8(Object *object, int enabled);
extern int func_1C71D8(Object *object, Owner *owner);
extern void func_1C6FF8(Object *object, int enabled);
extern int func_1C3008(Object *object, Owner *owner);
extern void func_1C2FD0(Object *object, int enabled);
extern int func_1C6D10(Object *object, Owner *owner);
extern void func_1C6B10(Object *object, int enabled);
extern float func_1C6CE8(Object *object);
extern unsigned char func_1C6CF8(Object *object);
extern void func_07FAE8(Object *object, int notify);

static __inline__ Class *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->class_count; i++) {
        if (D_002201B0->classes[i].id == id)
            return &D_002201B0->classes[i];
    }
    return 0;
}

static __inline__ const float *MaxFloat(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float AtLeast(float value, float least)
{
    return *MaxFloat(&value, &least);
}

static __inline__ const Count *MaxCount(const Count *a, const Count *b)
{
    return b->value < a->value ? a : b;
}

static __inline__ unsigned char AtLeastCount(unsigned char value, unsigned char least)
{
    Count a;
    Count b;

    a.value = value;
    b.value = least;
    return MaxCount(&a, &b)->value;
}

void func_199A08(Owner *owner, int enabled)
{
    State *state = owner->state;
    Class *entry;
    Object *object;
    Object *end;

    entry = FindClass(0x4B929E8F);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C66F0(object, owner)) {
                if (enabled) {
                    state->linked[state->linked_count] = object;
                    state->linked_count++;
                }
                func_1C6568(object, enabled);
            }
        }
    }
    entry = FindClass(0x3D81ECB2);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C8258(object, owner))
                func_1C80D8(object, enabled);
        }
    }
    entry = FindClass(0xF72A11E0);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C87F0(object, owner))
                func_1C8678(object, enabled);
        }
    }
    entry = FindClass(0xAE84E5E8);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C8D28(object, owner))
                func_1C8BB0(object, enabled);
        }
    }
    entry = FindClass(0xBF4AB208);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C8560(object, owner))
                func_1C83E8(object, enabled);
        }
    }
    entry = FindClass(0xD1AC7F02);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C71D8(object, owner))
                func_1C6FF8(object, enabled);
        }
    }
    entry = FindClass(0x1259BD6D);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C3008(object, owner))
                func_1C2FD0(object, enabled);
        }
    }
    entry = FindClass(0x60191325);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1C6D10(object, owner)) {
                func_1C6B10(object, enabled);
                state->duration = AtLeast(func_1C6CE8(object), 1.5f) * 30.0f;
                state->effect_count = AtLeastCount(func_1C6CF8(object), 1);
                state->effect = object;
            }
        }
    }
    if (!enabled) {
        entry = FindClass(0xCDE706C1);
        if (entry) {
            end = entry->objects + entry->count;
            for (object = entry->objects; object != end; object++) {
                if (object->flags & 1)
                    func_07FAE8(object, 1);
            }
        }
    }
}
