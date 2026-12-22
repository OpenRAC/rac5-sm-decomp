/* RAC5 role
 * Symbol: func_1C2358
 * Name: UpdateIdleBehavior
 * Kind: descriptive
 * Subsystem: Character / Idle animation
 * Confidence: medium
 * Behavior: Decrements the idle timer in the state record, and starts mode 3
 *   when the range test passes. When animation frame 12 is reached and the
 *   check in func_07CAB8 passes, it plays animation 10 and draws a new timer
 *   of 60 to 90 ticks. When the timer is not positive it picks at random
 *   between animation 12 with a maximum timer and modes 1 or 2.
 * Evidence: func_1C1DF8 is a planar range test around the object,
 *   func_07CE40 returns the frame index of the current animation, and
 *   func_07CD28 receives animation numbers 10 and 12 with a 0.15 blend time.
 *   The meaning of modes 1, 2 and 3 of func_1C1E90 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C2358; one complete USA placement
 */

/* LEVEL_01.REL:0x1C2358 */
typedef struct St {
    char pad_00[0x80];
    short timer;
} St;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    St *st;
} Obj;

extern int rand(void);
extern int func_1C1DF8(Obj *o);
extern void func_1C1E90(Obj *o, int state, int kind);
extern int func_07CE40(Obj *o);
extern int func_07CAB8(void *obj, int a);
extern void func_07CD28(void *obj, int id, int a, int b, float f, float g);

void func_1C2358(Obj *o)
{
    St *s;
    float spread;
    float r;
    float base;

    s = o->st;
    s->timer = s->timer - 1;
    if (func_1C1DF8(o) != 0) {
        func_1C1E90(o, o->state, 3);
        return;
    }
    if (func_07CE40(o) == 0xC) {
        if (func_07CAB8(o, 0) != 0) {
            func_07CD28(o, 0xA, 0, 1, 0.15000000596046448f, 0.0f);
            spread = 30.0f;
            r = (float)rand() * 4.656612873077393e-10f;
            base = 60.0f;
            s->timer = r * spread + base;
            return;
        }
    }
    if (s->timer > 0) {
        return;
    }
    switch (rand() % 3) {
    case 0:
        func_07CD28(o, 0xC, 0, 1, 0.15000000596046448f, 0.0f);
        s->timer = 0x7FFF;
        break;
    case 1:
        func_1C1E90(o, o->state, 1);
        break;
    case 2:
        func_1C1E90(o, o->state, 2);
        break;
    }
}
