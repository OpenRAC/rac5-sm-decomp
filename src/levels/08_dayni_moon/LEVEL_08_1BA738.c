/* RAC5 role
 * Symbol: func_1BA738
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
 *   table. D_0024FC50 holds the class list with 0x44-byte entries. func_0845F8
 *   tears down an active object.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BA738; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1BA738 */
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

extern Scene *D_0024FC50;

extern int func_1EF870(Object *object, Owner *owner);
extern void func_1EF6E8(Object *object, int enabled);
extern int func_1F13D8(Object *object, Owner *owner);
extern void func_1F1258(Object *object, int enabled);
extern int func_1F1970(Object *object, Owner *owner);
extern void func_1F17F8(Object *object, int enabled);
extern int func_1F1EA8(Object *object, Owner *owner);
extern void func_1F1D30(Object *object, int enabled);
extern int func_1F16E0(Object *object, Owner *owner);
extern void func_1F1568(Object *object, int enabled);
extern int func_1F0358(Object *object, Owner *owner);
extern void func_1F0178(Object *object, int enabled);
extern int func_1EC188(Object *object, Owner *owner);
extern void func_1EC150(Object *object, int enabled);
extern int func_1EFE90(Object *object, Owner *owner);
extern void func_1EFC90(Object *object, int enabled);
extern float func_1EFE68(Object *object);
extern unsigned char func_1EFE78(Object *object);
extern void func_0845F8(Object *object, int notify);

static __inline__ Class *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->class_count; i++) {
        if (D_0024FC50->classes[i].id == id)
            return &D_0024FC50->classes[i];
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

void func_1BA738(Owner *owner, int enabled)
{
    State *state = owner->state;
    Class *entry;
    Object *object;
    Object *end;

    entry = FindClass(0x4B929E8F);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1EF870(object, owner)) {
                if (enabled) {
                    state->linked[state->linked_count] = object;
                    state->linked_count++;
                }
                func_1EF6E8(object, enabled);
            }
        }
    }
    entry = FindClass(0x3D81ECB2);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1F13D8(object, owner))
                func_1F1258(object, enabled);
        }
    }
    entry = FindClass(0xF72A11E0);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1F1970(object, owner))
                func_1F17F8(object, enabled);
        }
    }
    entry = FindClass(0xAE84E5E8);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1F1EA8(object, owner))
                func_1F1D30(object, enabled);
        }
    }
    entry = FindClass(0xBF4AB208);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1F16E0(object, owner))
                func_1F1568(object, enabled);
        }
    }
    entry = FindClass(0xD1AC7F02);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1F0358(object, owner))
                func_1F0178(object, enabled);
        }
    }
    entry = FindClass(0x1259BD6D);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1EC188(object, owner))
                func_1EC150(object, enabled);
        }
    }
    entry = FindClass(0x60191325);
    if (entry) {
        end = entry->objects + entry->count;
        for (object = entry->objects; object != end; object++) {
            if (func_1EFE90(object, owner)) {
                func_1EFC90(object, enabled);
                state->duration = AtLeast(func_1EFE68(object), 1.5f) * 30.0f;
                state->effect_count = AtLeastCount(func_1EFE78(object), 1);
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
                    func_0845F8(object, 1);
            }
        }
    }
}
