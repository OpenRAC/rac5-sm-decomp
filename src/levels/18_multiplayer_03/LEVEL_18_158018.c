/* LEVEL_18:0x158018 -- dispatches an object's update by its mode byte, then latches the pending value. */
typedef struct SwitcherState {
    int pending;
    int latched;
    char pad08[8];
    float startAngle;
    float endAngle;
    float angle;
    float angularSpeed;
    float angularAcceleration;
    float rotationAxis[3];
    int timerSlot;
    char pad34[0x40 - 0x34];
    unsigned char timerSetting;
    unsigned char previousSetting;
    unsigned char phasePending;
} SwitcherState;

typedef struct Switcher {
    float side[3];
    char pad0C[0x20 - 0x0C];
    float axis[3];
    char pad2C[4];
    float position[3];
    char pad3C[9];
    unsigned char mode;
    char pad46;
    unsigned char direction;
    char pad48[0x10];
    SwitcherState *state;
    char pad5C[0x70 - 0x5C];
    float timer;
} Switcher;

extern int func_158100(Switcher *o);
extern void func_158500(Switcher *o);
extern void func_158518(Switcher *o, float dt);
extern void func_1586A8(Switcher *o, float dt);
extern void func_1581C8(Switcher *o);

void func_158018(Switcher *o, float dt)
{
    SwitcherState *a;
    unsigned int m;

    a = o->state;
    m = o->mode;
    if (m == 1) {
        if (a->phasePending == 0) {
            if (func_158100(o) == 0)
                func_158500(o);
            else
                func_158518(o, dt);
        } else {
            func_158518(o, dt);
        }
    } else if (m == 2) {
        func_1586A8(o, dt);
    } else if (m == 0) {
        if (o->timer > 2.0f) {
            if (func_158100(o))
                func_1581C8(o);
        }
    }
    if (a->pending)
        a->latched = a->pending;
}
