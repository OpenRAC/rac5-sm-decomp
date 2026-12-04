/* Handle object damage events and state transitions. */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct SwitchState SwitchState;
typedef struct Object Object;

typedef struct {
    char pad_00[0x30];
    SwitchState *switches;
    char pad_34[4];
    int disabled;
} Settings;

typedef struct {
    Vec4 hit;
    char pad_10[0x34];
    float lifetime;
    char pad_48[0xC];
    unsigned char switch_index;
} State;

struct Object {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *combat;
};

extern const float D_0023D580[], D_0023D590[];
extern void func_082F58(Object *, int);
extern void func_017B58(Object *, int, SwitchState *, unsigned char);
extern void func_1E2D58(Vec4 *, Object *, const Vec4 *, const Vec4 *, Object *, float, float);
extern void func_015108(Vec4 *, Object *, const Vec4 *, const Vec4 *, Object *);
extern void func_1B3F68(Object *, unsigned char, unsigned char);

int func_1B3B08(Object *object, int event, int strength, const Vec4 *position,
                const Vec4 *normal, Object *source, float damage)
{
    Settings *settings = object->settings;
    State *state = object->combat;

    if ((settings->disabled || object->state >= 18) && event != 7)
        return 1;

    if (event == 10) {
        func_082F58(object, 1);
        return 3;
    }

    if (event == 6 && state->lifetime > 0.0f)
        func_017B58(object, 1, settings->switches, state->switch_index);
    else if (event == 7)
        func_017B58(object, 0, settings->switches, state->switch_index);

    state->lifetime -= damage;
    if (state->lifetime <= 0.0f) {
        func_017B58(object, 0, settings->switches, state->switch_index);
        if (event == 11) {
            func_082F58(object, 1);
        } else {
            func_1E2D58(&state->hit, object, position, normal, source,
                        D_0023D580[strength], D_0023D590[strength]);
            func_1B3F68(object, object->state, 19);
        }
        return 3;
    }

    if (strength != 0) {
        func_015108(&state->hit, object, position, normal, source);
        state->hit.w = 0.0f;
        func_1B3F68(object, object->state, 17);
    }
    return 2;
}
