/* RAC5 role
 * Symbol: func_1A0930
 * Name: UpdateTimedBlast
 * Kind: descriptive
 * Subsystem: Actors / Timed effect
 * Confidence: medium
 * Behavior: Counts the object timer down by one per call. When it reaches
 *   zero it notifies nearby objects other than the owner through their class
 *   callback with a strength of 10, plays a positional sound, tears the object
 *   down and returns 1. Before that it updates the object, and in the last 60
 *   frames it draws a marker shape and in the last 15 enables an extra mode.
 *   It returns 0 while the timer runs.
 * Evidence: func_01BA68 collects up to four objects within range 2 and each
 *   one is called through slot 0x20 of its class with the position and
 *   direction of this object. func_081000 starts a positional sound and
 *   func_07CCA0 tears down an object. The object identity is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A0930; one complete USA placement
 */

/* LEVEL_10.REL:0x1A0930 */
typedef struct Obj Obj;
typedef struct Ent Ent;

typedef struct {
    char pad0[0x20];
    void (*f20)(Ent *e, int a, float f, int b, float *p, float *q, Obj *o);
} Cls;

struct Ent {
    char pad0[0x40];
    Cls *cls;
};

typedef struct {
    char pad0[0x90];
    Ent *f90;
} Priv;

struct Obj {
    char pad0[0x20];
    float v20[4];
    float pos[4];
    char pad1[0x58 - 0x40];
    Priv *priv;
    char pad2[0x70 - 0x5C];
    float t;
};

typedef struct {
    char pad0[0x14];
    float a;
    float b;
    float c;
    float d;
} Evt;

extern Evt *D_00211818;
extern int D_0023EADC;
extern void func_0EF270(unsigned int index, float *pos);
extern unsigned int func_01BA68(void *out, int capacity, const void *position, int class_mask, int state_mask, float range, int flags, int mode);
extern void func_081000(Obj *o, Evt *e, int a, int b, int c, int d, int e2, int f, float f0, float f1, float f2, float f3);
extern void func_07CCA0(Obj *o, int a);
extern void func_1A0020(Obj *o);
extern void func_0789D0(Priv *p, int a, int b, int c);
extern void func_078E28(float t, Priv *p, float *pos, float *dir, int mode);

int func_1A0930(Obj *o)
{
    Ent *list[4];
    Priv *p;
    Evt *ev;
    unsigned i;
    unsigned n;

    p = o->priv;
    o->t = o->t - 1.0f;
    if (o->t <= 0.0f) {
        func_0EF270(0, o->pos);
        n = func_01BA68(list, 4, o->pos, 0x169, 0x101, 2.0f, 0xAE3E, 1);
        for (i = 0; i < n; i++) {
            if (list[i] != p->f90 && list[i]->cls->f20 != 0)
                list[i]->cls->f20(list[i], 0, 10.0f, 3, o->pos, o->v20, o);
        }
        ev = D_00211818;
        if (ev != 0)
            func_081000(o, ev, 0, 0, 0, 0, 0, 1, ev->a, ev->b, ev->c, ev->d);
        func_07CCA0(o, 1);
        return 1;
    }
    func_1A0020(o);
    if (o->t <= 60.0f) {
        if (o->t <= 15.0f)
            func_0789D0(p, 1, D_0023EADC, 1);
        func_078E28(0.25f, p, (float *)((char *)p + 0x28), (float *)((char *)p + 0x34), 2);
    }
    return 0;
}
