/* 604 of 620 bytes in USA LEVEL_02, first difference +0x0.
 * Revisit the guard branches and saved strength argument.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct SwitchState SwitchState;
typedef struct Object Object;

typedef struct {
    char pad_00[0x34];
    SwitchState *switches;
    int disabled;
} Settings;

typedef struct {
    char pad_00[0x68];
    Vec4 hit;
    char pad_78[0xC];
    float accumulated;
    char pad_88[8];
    unsigned char switch_index;
} State;

struct Object {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *combat;
    char pad_5c[0x14];
    float reaction_time;
};

extern const float D_0022ED80[][4][4];
extern int D_0022F770;
extern int func_028A78(void);
extern void func_082F58(Object *, int);
extern void func_017B58(Object *, int, SwitchState *, unsigned char);
extern void func_015108(Vec4 *, Object *, const Vec4 *, const Vec4 *, Object *);
extern void func_1BEE60(Object *, unsigned char, unsigned char);

int func_1BE9C8(Object *object, int event, int strength, const Vec4 *position,
                const Vec4 *normal, Object *source, float damage)
{
    Settings *settings = object->settings;
    State *state = object->combat;
    int index;
    float threshold;
    int special;
    unsigned char current;

    if ((settings->disabled || object->state == 22 || object->state == 23 ||
         object->state == 24) && event != 7)
        return 1;

    index = func_028A78();
    threshold = D_0022ED80[D_0022F770 - 1][index][1];
    if (event == 6 && state->accumulated < threshold)
        func_017B58(object, 1, settings->switches, state->switch_index);
    else if (event == 7)
        func_017B58(object, 0, settings->switches, state->switch_index);
    else if (event == 10) {
        func_082F58(object, 1);
        return 3;
    }

    state->accumulated += damage;
    current = object->state;
    if (current == 9)
        return 2;

    special = current == 1 || current == 3;
    func_015108(&state->hit, object, position, normal, source);
    state->hit.w = 0.0f;
    if (threshold <= state->accumulated) {
        func_017B58(object, 0, settings->switches, state->switch_index);
        if (event == 11)
            func_082F58(object, 1);
        else
            func_1BEE60(object, object->state, special ? 23 : 22);
        return 3;
    }

    current = object->state;
    if (current != 20 && current != 21 && current != 18 &&
        60.0f <= object->reaction_time && strength != 0)
        func_1BEE60(object, object->state, special ? 21 : 20);
    return 2;
}
