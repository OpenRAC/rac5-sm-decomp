/* Initialize Boulder state and start its positional sound when available. */
typedef struct GDE_Sound {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} GDE_Sound;

typedef struct Obj Obj;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    unsigned char sub;
    char pad47[0x64 - 0x47];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    int f70;
} CallbackState;

extern GDE_Sound *D_003AAE30;
extern void func_0872A0(Obj *o, GDE_Sound *sound, Voice **handle, int loop, int c4,
                        int b1, unsigned char prio, int b0, float f0, float f1,
                        float f2, float f3);

int func_161D38(Obj *o)
{
    CallbackState *state = (CallbackState *)o;
    GDE_Sound *t;

    state->mode = 1;
    state->f70 = 0;
    state->sub = 0;
    state->flags |= 0x20;
    t = D_003AAE30;
    if (t != 0) {
        func_0872A0(o, t, 0, 0, 0, 0, 0, 1, t->f14, t->f18, t->f1C, t->f20);
    }
    return 1;
}
