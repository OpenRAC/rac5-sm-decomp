/* USA Metalis, Dayni Moon and Treehouse, 1568 bytes each. The pinned
 * route links 1500 bytes and differs by 324, 329 and 329 words, first
 * at entry. Reopen with the original class lookup and per-class scan
 * layout, then verify the placement-specific scene and helper bindings.
 */
typedef struct {
    unsigned char pad00[0x64];
    unsigned int flags;
    unsigned char pad68[0x18];
} SceneActor;

typedef struct {
    unsigned char pad00[0x0C];
    SceneActor *actors;
    unsigned char pad10[0x14];
    unsigned int id;
    unsigned char pad28[8];
    unsigned int count;
    unsigned char pad34[0x10];
} Class;

typedef struct {
    unsigned char pad00[0x34];
    Class *classes;
    unsigned int class_count;
} Scene;

typedef struct {
    unsigned char pad00[8];
    SceneActor *linked[10];
    SceneActor *effect;
    unsigned char pad34[0xC];
    float duration;
    unsigned char pad44[4];
    unsigned int linked_count;
    unsigned char effect_count;
} State;

typedef struct {
    unsigned char pad00[0x58];
    State *state;
} Owner;

struct Obj1C6568;
struct Obj1C83E8;
struct EffectActor;
struct EffectCountRecord;
struct O07C670;

extern Scene *D_002201B0;
extern int func_1C66F0(char *actor, int owner);
extern void func_1C6568(struct Obj1C6568 *actor, int enabled);
extern int func_1C8258(char *actor, int owner);
extern void func_1C80D8(struct Obj1C6568 *actor, int enabled);
extern int func_1C87F0(char *actor, int owner);
extern void func_1C8678(struct Obj1C83E8 *actor, int enabled);
extern int func_1C8D28(char *actor, int owner);
extern void func_1C8BB0(struct Obj1C83E8 *actor, int enabled);
extern int func_1C8560(char *actor, int owner);
extern void func_1C83E8(struct Obj1C83E8 *actor, int enabled);
extern int func_1C71D8(char *actor, int owner);
extern void func_1C6FF8(struct EffectActor *actor, int enabled);
extern int func_1C3008(char *actor, int owner);
extern void func_1C2FD0(char *actor, int enabled);
extern int func_1C6D10(char *actor, int owner);
extern void func_1C6B10(struct EffectActor *actor, int enabled);
extern float func_1C6CE8(void *actor);
extern unsigned char func_1C6CF8(struct EffectCountRecord *actor);
extern void func_07FAE8(struct O07C670 *actor, int notify);

static __inline__ Class *find_class(unsigned int id)
{
    Scene *scene = D_002201B0;
    Class *entry = scene->classes;
    unsigned int i;

    for (i = 0; i < scene->class_count; i++, entry++) {
        if (entry->id == id)
            return entry;
    }
    return 0;
}

void func_199A08(void *object, int enabled)
{
    Owner *owner = object;
    State *state = owner->state;
    Class *entry;
    SceneActor *actor;
    SceneActor *end;

    entry = find_class(0x4B929E8Fu);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C66F0((char *)actor, (int)owner)) {
                if (enabled != 0) {
                    state->linked[state->linked_count] = actor;
                    state->linked_count++;
                }
                func_1C6568((struct Obj1C6568 *)actor, enabled);
            }
        }
    }

    entry = find_class(0x3D81ECB2u);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C8258((char *)actor, (int)owner))
                func_1C80D8((struct Obj1C6568 *)actor, enabled);
        }
    }

    entry = find_class(0xF72A11E0u);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C87F0((char *)actor, (int)owner))
                func_1C8678((struct Obj1C83E8 *)actor, enabled);
        }
    }

    entry = find_class(0xAE84E5E8u);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C8D28((char *)actor, (int)owner))
                func_1C8BB0((struct Obj1C83E8 *)actor, enabled);
        }
    }

    entry = find_class(0xBF4AB208u);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C8560((char *)actor, (int)owner))
                func_1C83E8((struct Obj1C83E8 *)actor, enabled);
        }
    }

    entry = find_class(0xD1AC7F02u);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C71D8((char *)actor, (int)owner))
                func_1C6FF8((struct EffectActor *)actor, enabled);
        }
    }

    entry = find_class(0x1259BD6Du);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C3008((char *)actor, (int)owner))
                func_1C2FD0((char *)actor, enabled);
        }
    }

    entry = find_class(0x60191325u);
    if (entry != 0) {
        end = entry->actors + entry->count;
        for (actor = entry->actors; actor != end; actor++) {
            if (func_1C6D10((char *)actor, (int)owner)) {
                float duration;
                unsigned char count;

                func_1C6B10((struct EffectActor *)actor, enabled);
                duration = func_1C6CE8(actor);
                state->duration = (duration > 1.5f ? 1.5f : duration) * 30.0f;
                count = func_1C6CF8((struct EffectCountRecord *)actor);
                state->effect = actor;
                state->effect_count = count > 1 ? count : 1;
            }
        }
    }

    if (enabled == 0) {
        entry = find_class(0xCDE706C1u);
        if (entry != 0) {
            end = entry->actors + entry->count;
            for (actor = entry->actors; actor != end; actor++) {
                if (actor->flags & 1)
                    func_07FAE8((struct O07C670 *)actor, 1);
            }
        }
    }
}
