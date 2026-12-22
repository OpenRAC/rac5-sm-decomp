/* RAC5 role
 * Symbol: func_1F9E28
 * Name: SetArenaPaused
 * Kind: descriptive
 * Subsystem: Level control / Pause
 * Confidence: medium
 * Behavior: Switches a controller between two modes according to the flag.
 *   It stores the flag, writes its inverse into a shared state bit, updates
 *   one status bit and calls the optional handler of each listed object, then
 *   forwards the flag to three groups of child objects. When switching on it
 *   raises a global flag and copies a 64-byte block from the saved source;
 *   when switching off it calls the reset routine and clears the flags.
 * Evidence: func_17C4A0 and func_17CA08 are the accepted transition handlers
 *   of the last two child groups and func_0BDF38 is called only when switching
 *   off. The meaning of the 64-byte block and the name of the mode are not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F9E28; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1F9E28 */
typedef struct {
    char pad0[0x64];
    unsigned int f64_0 : 5;
    unsigned int f64_5 : 1;
} Obj;
typedef struct {
    Obj *o;
    void (**fn)(Obj *o, int on);
} Entry;
typedef struct P P;
typedef struct {
    char pad0[8];
    void (*fn)(void *o, int on, P *p);
} VT;
struct P {
    VT *vt;
};
typedef struct {
    char pad0[0x58];
    P *p58;
} Child;
typedef struct {
    Entry ents[8];
    char *src;
    unsigned char n44;
    char pad45;
    unsigned char on46;
    unsigned char n47;
    unsigned char n48;
    unsigned char n49;
    unsigned char f4A;
} State;
typedef struct {
    char pad0[0x54];
    Child **list54;
    State *st;
} Self;
typedef struct {
    char b[64];
} Blk;
typedef struct {
    char pad0[0x960];
    unsigned long long q_0 : 42;
    unsigned long long q_42 : 1;
} Flags;

extern Flags D_002843D0;
extern char D_00237F8E;
extern Blk D_0027EE78;
extern void func_17C4A0(void *object, int transitioning);
extern void func_17CA08(void *object, int transitioning);
extern void func_0BDF38(void);

void func_1F9E28(Self *self, int on)
{
    State *s = self->st;
    Child **l;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int m;

    s->on46 = on;
    D_002843D0.q_42 = on ^ 1;
    for (i = 0; i < s->n44; i++) {
        Obj *o = s->ents[i].o;

        o->f64_5 = on ^ 1;
        if (*s->ents[i].fn)
            (*s->ents[i].fn)(o, on);
    }
    l = self->list54;
    for (j = 0; j < s->n47; j++) {
        Child *c = l[j];
        P *q = c->p58;

        q->vt->fn(c, on, q);
    }
    for (k = 0; k < s->n48; k++)
        func_17C4A0(l[0x10 + k], on);
    for (m = 0; m < s->n49; m++)
        func_17CA08(l[0x14 + m], on);
    if (on) {
        if (s->src) {
            Blk *b = *(Blk **)s->src;

            D_00237F8E = 1;
            D_0027EE78 = *b;
        }
    } else {
        func_0BDF38();
        s->f4A = 0;
        D_00237F8E = 0;
    }
}
