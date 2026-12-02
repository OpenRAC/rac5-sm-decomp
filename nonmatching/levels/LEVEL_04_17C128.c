/* USA LEVEL_04.REL:0x17C128, motion activation and teardown.
 * The pinned route links all 200 bytes at Metalis. The Dayni Moon copy has
 * eight distinct local call addresses. Reopen when its call roles have
 * qualified placement bindings, including an accepted control for the spawn.
 * The spawned object's prefix follows LEVEL_04_176790.c.
 */
struct Obj;
struct O07C670;
struct S1E7138;
struct Cfg176790;
struct State176790;

struct Obj176790 {
    char pad_00[0x46];
    unsigned char b_46;
    char pad_47[0x0D];
    struct Cfg176790 *p_54;
    struct State176790 *p_58;
    char pad_5C[0x08];
    unsigned int w_64;
};

struct MotionHandles {
    char pad_00[4];
    struct O07C670 *attached;
    char *sound;
};

struct MotionState {
    char pad_00[0x9C];
    struct MotionHandles handles;
    char effect[0x5C];
    struct Obj176790 *spawned;
};

struct MotionConfig {
    char pad_00[4];
    int kind;
};

struct MotionObject {
    char pad_00[0x54];
    struct MotionConfig *config;
    struct MotionState *state;
};

extern void func_1E50F0(struct Obj *object);
extern void func_07FAE8(struct O07C670 *object, int notify);
extern void func_083F98(char *sound);
extern void func_1E7138(struct S1E7138 *effect);
extern void func_07FC48(char *object);
extern struct Obj176790 *func_17B010(struct Obj176790 *object, int kind);

void func_17C128(char *raw_object, int enable)
{
    struct MotionObject *object = (struct MotionObject *)raw_object;
    struct MotionConfig *config = object->config;
    struct MotionState *state = object->state;

    if (enable == 0) {
        struct MotionHandles *handles = &state->handles;
        struct Obj176790 *spawned;

        func_1E50F0((struct Obj *)object);
        if (handles->attached != 0) {
            func_07FAE8(handles->attached, 1);
            handles->attached = 0;
        }
        if (handles->sound != 0) {
            func_083F98(handles->sound);
            handles->sound = 0;
        }
        func_1E7138((struct S1E7138 *)state->effect);

        spawned = state->spawned;
        if (spawned != 0) {
            func_07FAE8((struct O07C670 *)spawned, 1);
            if (spawned->w_64 & 6) {
                func_07FC48((char *)spawned);
            }
            state->spawned = 0;
        }
    } else {
        state->spawned = func_17B010((struct Obj176790 *)object, config->kind);
        if (state->spawned == 0) {
            func_07FAE8((struct O07C670 *)object, 1);
        }
    }
}
