/* USA LEVEL_18.REL at 0x157EB8. Updates the multiplayer switcher and queues
 * its deferred phase callback.
 */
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

struct Obj;

extern void func_158018(Switcher *object, float step);
extern struct Obj *func_111470(Vec *position, float *squaredDistance);
extern unsigned int func_111BB8(void);
extern unsigned char func_157FF8(char *object);
extern int func_158008(char *object);
extern int func_072E40(void *argument, void (*callback)(void *), unsigned int key);
extern void func_158A10(void *);

void func_157EB8(Switcher *object, float step)
{
    Aux *state;
    float distance;

    object->timer += step;
    func_158018(object, step);
    state = object->aux;
    if (func_111470(&object->position, &distance) == 0 || !(distance < 9216.0f))
        return;
    if (func_111BB8() || !func_158008((char *)object)) {
        object->direction = 0;
    } else if (func_157FF8((char *)object) == 0) {
        object->direction = 1;
        state->phase += state->speed * step;
        if (state->phase > 1.0f)
            state->phase -= 1.0f;
    } else {
        object->direction = 2;
        state->phase -= state->speed * step;
        if (state->phase < -1.0f)
            state->phase += 1.0f;
    }
    func_072E40(object, func_158A10, 1);
}
