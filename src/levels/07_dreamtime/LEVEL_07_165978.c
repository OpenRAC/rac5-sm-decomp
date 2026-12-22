/* RAC5 role
 * Symbol: func_165978
 * Name: UpdateSwitchCountdown
 * Kind: inferred
 * Subsystem: Dreamtime / Timed device
 * Confidence: medium
 * Behavior: State tick of a device with a countdown. In state 7, once the
 *   phase is above 6, it subtracts the frame time from the countdown. In phase
 *   7 it moves to phase 8 when half of the full time D_0021B9DC is left and
 *   sets two colors to red. When the countdown runs out it resets the record,
 *   returns to phase 3, moves its marker, updates both sides, creates an
 *   object at its position and sets flags on its two linked objects and
 *   itself.
 * Evidence: The two colors are written as 0xFF0000FF to D_0021B9E0 and
 *   D_0021B9E4, func_16B4B0 is called for side 0 and side 1, and bit 0x10 is
 *   set in the flags of both linked objects. What the device is in the level
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x165978; one complete USA placement
 */

/* LEVEL_07.REL:0x165978 */
typedef struct Fx {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Fx;

typedef struct Child {
    char pad00[0x64];
    unsigned int flags;
} Child;

typedef struct Link {
    char pad00[0x1C];
    Child *a;
    Child *b;
} Link;

typedef struct Data {
    char padB8[0xB8];
    float fB8;
    float fBC;
    char padC0[0x20];
    int wE0;
    char padE4[0x28];
    float f10C;
} Data;

typedef struct Obj {
    char pad00[0x20];
    char pos0[0x10];
    char pos1[0x10];
    char pad40[5];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    Link *link;
    Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float f70;
} Obj;

extern float D_0021B9DC;
extern unsigned int D_0021B9E0;
extern unsigned int D_0021B9E4;
extern Fx *D_0021B9D4;
extern char D_00234B78[];
extern char D_00234B60[];

extern void func_169A58(Obj *o, Data *d);
extern void func_0B4320(unsigned char mode, float a, float b);
extern void func_082CA0(int a);
extern void func_082B38(Obj *o, Fx *fx, int e, int f, int g, int h, int i, int j, float a, float b, float c, float d);
extern int func_16B4B0(Obj *o, unsigned char side);
extern void *func_1C3A90(char *a, char *b, int c, Obj *o, char *p);
extern void func_0F0730(int a, char *p);

static __inline__ void PlaceMarker(Obj *o, Fx *m)
{
    if (m != 0) {
        func_082B38(o, m, 0, 0, 0, 0, 0, 1, m->f14, m->f18, m->f1C, m->f20);
    }
}

static __inline__ void ClearMarker(Data *d)
{
    if (d->wE0 != 0) {
        func_082CA0(d->wE0);
    }
}

long func_165978(Obj *o, float dt)
{
    Link *link = o->link;
    Data *d = o->data;

    if (o->state == 7 && o->phase > 6) {
        d->f10C -= dt;
        if (o->phase == 7 && d->f10C <= D_0021B9DC * 0.5f) {
            D_0021B9E0 = 0xFF0000FF;
            D_0021B9E4 = 0xFF0000FF;
            o->f70 = 0.0f;
            o->phase = 8;
            func_169A58(o, d);
        } else if (o->phase > 7 && d->f10C <= 0.0f) {
            d->f10C = 0.0f;
            func_169A58(o, d);
            d->fB8 = 0.05f;
            d->fBC = 0.0f;
            o->f70 = 0.0f;
            o->phase = 3;
            func_0B4320(0x5A, 1.0f, 0.0f);
            ClearMarker(o->data);
            PlaceMarker(o, D_0021B9D4);
            func_16B4B0(o, 0);
            func_16B4B0(o, 1);
            func_1C3A90(D_00234B78, D_00234B60, 0x5F15110, o, o->pos0);
            func_0F0730(3, o->pos1);
            link->a->flags |= 0x10;
            link->b->flags |= 0x10;
            o->flags |= 0x20;
            o->flags &= ~0x40000;
        }
    }
    return 0;
}
