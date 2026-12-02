/* LEVEL_18:0x158018 -- dispatches an object's update by its mode byte, then latches the pending value. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Aux {
    int pending;
    int latched;
    char pad08[0x2C];
    float phase;
    float speed;
    char pad3C[6];
    unsigned char flag;
} Aux;

typedef struct Switcher {
    char pad0[0x30];
    Vec position;
    char pad3C[9];
    unsigned char mode;
    char pad46;
    unsigned char direction;
    char pad48[0x10];
    Aux *aux;
    char pad5C[0x14];
    float timer;
} Switcher;

extern int func_158100(Switcher *o);
extern void func_158500(Switcher *o);
extern void func_158518(Switcher *o, float dt);
extern void func_1586A8(Switcher *o, float dt);
extern void func_1581C8(Switcher *o);

void func_158018(Switcher *o, float dt)
{
    Aux *a;
    unsigned int m;

    a = o->aux;
    m = o->mode;
    if (m == 1) {
        if (a->flag == 0) {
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
