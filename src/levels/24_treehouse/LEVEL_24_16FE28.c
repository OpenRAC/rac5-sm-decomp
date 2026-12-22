/* RAC5 role
 * Symbol: func_16FE28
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
 *   table. D_001D7A10 holds the class list with 0x44-byte entries. func_076D68
 *   tears down an active object.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x16FE28; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x16FE28 */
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

extern Scene *D_001D7A10;

extern int func_195318(Object *object, Owner *owner);
extern void func_195190(Object *object, int enabled);
extern int func_196E80(Object *object, Owner *owner);
extern void func_196D00(Object *object, int enabled);
extern int func_197418(Object *object, Owner *owner);
extern void func_1972A0(Object *object, int enabled);
extern int func_197950(Object *object, Owner *owner);
extern void func_1977D8(Object *object, int enabled);
extern int func_197188(Object *object, Owner *owner);
extern void func_197010(Object *object, int enabled);
extern int func_195E00(Object *object, Owner *owner);
extern void func_195C20(Object *object, int enabled);
extern int func_191C30(Object *object, Owner *owner);
extern void func_191BF8(Object *object, int enabled);
extern int func_195938(Object *object, Owner *owner);
extern void func_195738(Object *object, int enabled);
extern float func_195910(Object *object);
extern unsigned char func_195920(Object *object);
extern void func_076D68(Object *object, int notify);

static __inline__ Class *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001D7A10->class_count; i++) {
        if (D_001D7A10->classes[i].id == id)
            return &D_001D7A10->classes[i];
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

void func_16FE28(Owner *owner, int enabled)
{
    State *state = owner->state;
    Class *entry;
    Object *object;
    Object *end;

    entry = FindClass(0x4B929E8F);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_195318(object, owner)) {
                if (enabled) {
                    state->linked[state->linked_count] = object;
                    state->linked_count++;
                }
                func_195190(object, enabled);
            }
        }
    }
    entry = FindClass(0x3D81ECB2);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_196E80(object, owner))
                func_196D00(object, enabled);
        }
    }
    entry = FindClass(0xF72A11E0);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_197418(object, owner))
                func_1972A0(object, enabled);
        }
    }
    entry = FindClass(0xAE84E5E8);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_197950(object, owner))
                func_1977D8(object, enabled);
        }
    }
    entry = FindClass(0xBF4AB208);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_197188(object, owner))
                func_197010(object, enabled);
        }
    }
    entry = FindClass(0xD1AC7F02);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_195E00(object, owner))
                func_195C20(object, enabled);
        }
    }
    entry = FindClass(0x1259BD6D);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_191C30(object, owner))
                func_191BF8(object, enabled);
        }
    }
    entry = FindClass(0x60191325);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_195938(object, owner)) {
                func_195738(object, enabled);
                state->duration = AtLeast(func_195910(object), 1.5f) * 30.0f;
                state->effect_count = AtLeastCount(func_195920(object), 1);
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
                    func_076D68(object, 1);
            }
        }
    }
}
