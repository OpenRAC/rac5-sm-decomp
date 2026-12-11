/* LEVEL_06:0x183968 -- release four effect handles of an object */
extern void func_090550(int handle);
extern int D_001E5298;

typedef struct { int h[4]; } Fx;
typedef struct { char pad00[0x58]; Fx *fx; } Obj;

#define RELEASE(slot) do { \
    if ((slot) != 0) { \
        if ((slot) == D_001E5298) D_001E5298 = 0; else func_090550(slot); \
    } \
    (slot) = 0; \
} while (0)

void func_183968(Obj *o)
{
    Fx *fx = o->fx;

    RELEASE(fx->h[0]);
    RELEASE(fx->h[1]);
    RELEASE(fx->h[2]);
    RELEASE(fx->h[3]);
}
