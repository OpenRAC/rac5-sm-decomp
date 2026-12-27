/* RAC5 role
 * Symbol: func_1897C8
 * Name: UpdateInitialCamera
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Applies five initial view settings while waiting for input. Once two ticks
 *   have elapsed, qualifying input switches the view with a 1/50 second step and
 *   removes the camera.
 * Evidence: The InitialCamera update excludes mask 0x08 from func_08A0F0 and calls
 *   func_003170 with the point from func_01AA20 before removal.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x18AB58
 */
typedef struct State {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    char pad;
    unsigned char flag;
} State;

typedef struct Obj {
    char pad0[0x54];
    State *state;
    char pad1[0x70 - 0x58];
    float tick;
} Obj;

typedef struct Vec3 Vec3;

extern void func_0018A0(int a);
extern unsigned int func_08A0F0(int a);
extern Vec3 *func_01AA20(void);
extern void func_003170(float rate, Vec3 *pos, int snap);
extern void func_07E7F0(Obj *o, int a);
extern void func_0036E8(int a, int b, float x, float y);
extern void func_003718(float x, int a, float y, int b);
extern void func_003748(int a, float x, float y, int b);
extern void func_003838(float x, int a, float y, int b);
extern void func_003888(float x, float y, int a, int b);
extern void func_03C388(int a);
extern void func_003BA0(int a);

void func_1897C8(Obj *self)
{
    State *s;
    State *t;

    s = self->state;
    func_0018A0(0);
    if (s->flag == 0) {
        if (self->tick >= 2.0f) {
            s->flag = (func_08A0F0(2) & ~8) != 0;
        }
    }
    self->tick = self->tick + 1.0f;
    if (self->tick >= 2.0f) {
        if (s->flag != 0) {
            func_003170((1.0f / 50.0f), func_01AA20(), 0);
            func_07E7F0(self, 1);
            return;
        }
    }
    t = self->state;
    func_0036E8(0xC8, 3, t->f0, 1.0f);
    func_003718(t->f4, 0xC8, 1.0f, 3);
    func_003748(0xC8, t->f10, 1.0f, 3);
    func_003838(t->fC, 0xC8, 1.0f, 3);
    func_003888(t->f8, 1.0f, 0xC8, 3);
    func_03C388(1);
    func_003BA0(0);
}
