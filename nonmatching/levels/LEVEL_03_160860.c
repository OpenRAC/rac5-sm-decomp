/* 532 of 536 bytes in USA LEVEL_03 with divpad, first difference +0x8.
 * Revisit the state ranges and common response return.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct SwitchState SwitchState;
typedef struct Object Object;
typedef struct Pool Pool;
struct Pool {
    char pad_00[0x68];
};

typedef struct {
    char pad_00[0x2C];
    SwitchState *switches;
    int disabled;
} Settings;

typedef struct {
    unsigned short proxy;
    char pad_02;
    unsigned char pool;
    char pad_04[0x20];
    Vec4 hit;
    char pad_34[0xC];
    unsigned char switch_index;
    char pad_41[0x1B];
    float lifetime;
    float response_time;
} State;

struct Object {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *combat;
};

extern const float D_00238F48[];
extern Pool D_0024A578[];
extern void func_016F78(Object *, int, SwitchState *, unsigned char);
extern void func_07C468(Object *, int);
extern void func_1DE858(Vec4 *, Object *, const Vec4 *, const Vec4 *, Object *, float, float);
extern void func_162010(Object *, int);
extern void func_095488(Pool *, unsigned short);

int func_160860(Object *object, int event, int strength, const Vec4 *position,
                const Vec4 *normal, Object *source, float damage)
{
    unsigned char mode = object->state;
    Settings *settings = object->settings;
    State *state = object->combat;

    if ((mode == 16 || mode == 17 || mode == 19 || mode == 20) && event != 7)
        return 1;

    if (event == 6)
        func_016F78(object, 1, settings->switches, state->switch_index);
    else if (event == 7)
        func_016F78(object, 0, settings->switches, state->switch_index);
    else if (event == 10) {
        func_07C468(object, 1);
        return 3;
    }

    if (settings->disabled)
        return 1;

    state->lifetime -= damage;
    if (state->lifetime <= 0.0f) {
        func_016F78(object, 0, settings->switches, state->switch_index);
        if (event == 11) {
            func_07C468(object, 1);
        } else {
            func_1DE858(&state->hit, object, position, normal, source,
                        D_00238F48[strength], 0.21666668f);
            func_162010(object, 19);
            if (state->proxy != 0xFFFF) {
                func_095488(&D_0024A578[state->pool], state->proxy);
                state->proxy = 0xFFFF;
            }
        }
        return 3;
    }

    if (object->state == 21)
        return 2;
    if (state->response_time > 1.5f && strength != 0) {
        state->response_time = 0.0f;
        func_162010(object, 21);
    }
    return 2;
}
