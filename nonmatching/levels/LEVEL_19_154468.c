/* USA REL comparison using gnu-ee-trial-divpad / gnu-ee-trial.
 * LEVEL_19.REL:154468 484/484 B, 12 different words, first +0xE0.
 * Retry when the following can be checked against retail.
 * Recover the cleanup path’s early sweep-table byte load and delayed index test without changing the callback ABI.
 */

typedef struct Object Object;
typedef struct LinkedObject LinkedObject;
typedef struct SweepTable SweepTable;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned short sweepIndex;
    unsigned char pad02, sweepTable;
    char pad04[0x20];
    Vec4 direction;
    char pad34[0x10];
    float timer;
    char pad48[8];
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x30];
    LinkedObject *linked;
} Settings;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x0E];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

struct SweepTable {
    char data[0x68];
};

extern SweepTable D_001DE578[];
extern void func_0154A0(Object *, int, LinkedObject *, unsigned char);
extern void func_0868F0(SweepTable *, unsigned int);
extern void func_145448(LinkedObject *, unsigned char);
extern void func_183560(Vec4 *, Object *, const Vec3 *, const Vec4 *, Object *, float, float);
extern void func_154A90(Object *, int, int);
extern void func_113EB0(Object *, int);

int func_154468(float step, Object *object, int event, int unused,
                const Vec3 *point, const Vec4 *direction, Object *source)
{
    Settings *settings = object->settings;
    State *state = object->state;
    float timer;

    if (event != 7 && ((object->flags & 8) || object->mode == 0x10))
        return 1;

    if (event == 6 && state->timer > 0.0f)
        func_0154A0(object, 1, settings->linked, state->slot);
    else if (event == 7)
        func_0154A0(object, 0, settings->linked, state->slot);
    else if (event == 10)
        goto release;

    timer = state->timer - step;
    state->timer = timer;
    if (!(timer <= 0.0f))
        goto active;
    func_0154A0(object, 0, settings->linked, state->slot);

    if (event == 11) {
release:
        if (state->sweepIndex != 0xFFFF) {
            func_0868F0(&D_001DE578[state->sweepTable], state->sweepIndex);
            state->sweepIndex = 0xFFFF;
        }
        func_145448(settings->linked, state->slot);
    } else {
        func_183560(&state->direction, object, point, direction, source,
                    0.26666668f, 0.23333335f);
        func_154A90(object, object->mode, 0x14);
    }
    func_113EB0(source, 1);
    return 3;

active:
    return 2;
}
