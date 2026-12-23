/* RAC5 role
 * Symbol: func_18D850
 * Name: LunaCamera::update
 * Kind: recovered
 * Subsystem: Luna / Camera
 * Confidence: high
 * Behavior: Per-frame update of the camera that Luna carries. State 1 clears
 *   two flags of the object after 1.2 seconds of its animation. State 2 counts
 *   a timer down; when it ends, a sound with one spark at the camera is
 *   started and the timer gets a random length from 15 to 29 frames. State 4
 *   returns to state 0 when the animation has ended. The frame time is not
 *   read.
 * Evidence: The class table of the module names this function as the update
 *   callback of LunaCamera. func_07CA90 returns the time of the running
 *   animation, func_07CAB8 tells whether it has ended, func_0809D0 starts a
 *   positional sound, func_0DC120 a spark effect and func_18DA70 changes the
 *   state.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18D850; one complete USA placement
 */

/* LEVEL_01.REL:0x18D850 */
typedef struct {
    float f[4];
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float v[4];
} Vector;

typedef struct Cam {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Cam;

typedef struct Obj {
    Matrix mat;
    char pad_40[5];
    unsigned char state;
    char pad_46[0x1E];
    int flags;
    char pad_68[8];
    float timer;
} Obj;

extern Cam *D_00208714;
extern Vector D_00223AA8;

extern int rand(void);
extern float func_07CA90(void *a0);
extern int func_07CAB8(char *a0, int a1);
extern void func_126100(Vec4 *dst, Matrix *mat, Vector *vec);
extern void func_0809D0(void *obj, Cam *cam, float a, float b, float c, float d, int p6, int p7, int p8, int p9, int p10, int p11);
extern void func_0DC120(float a, float b, float c, int d, Vec4 *e, int f, int g, int h, int i, unsigned int j);
extern void func_18DA70(Obj *o, int a);

static __inline__ int RandMod(int n)
{
    return rand() % n;
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void func_18D850(Obj *o, float step)
{
    Vec4 v;
    float a;
    float b;

    switch (o->state) {
    case 1:
        if (func_07CA90(o) >= 1.2f) {
            o->flags = o->flags & ~0x20;
            o->flags = o->flags & ~0x40000;
        }
        break;
    case 2:
        if (o->timer <= 0.0f) {
            if (D_00208714 != 0) {
                func_0809D0(o, D_00208714, D_00208714->f14, D_00208714->f18, D_00208714->f1C, D_00208714->f20, 0, 0, 0, 0, 0, 1);
            }
            func_126100(&v, &o->mat, &D_00223AA8);
            a = RandRange(0.75f, 1.0f);
            b = RandRange(0.03f, 0.06f);
            func_0DC120(a, 0.0f, b, 0, &v, 0xAAFFFFFF, 0, 7, 0, 0xFFFFFFFF);
            o->timer = (float)(RandMod(15) + 15);
        }
        o->timer = o->timer - 1.0f;
        break;
    case 4:
        if (func_07CAB8((char *)o, 0) != 0) {
            func_18DA70(o, 0);
        }
        break;
    }
}
