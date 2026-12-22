/* RAC5 role
 * Symbol: func_158CF8
 * Name: UpdateMatchController
 * Kind: inferred
 * Subsystem: Multiplayer / Mode controller
 * Confidence: medium
 * Behavior: Update method of the controller of one multiplayer mode. It
 *   counts the match timer down to zero, reports the remaining time while the
 *   timer display is active and ends the match when it reaches zero. Otherwise
 *   it forgets a removed helper object and, while the controller is active and
 *   has no helper, places the mode's marker once, counts frames and spawns the
 *   helper object from the resource list on the fourth one. Three further
 *   update steps follow.
 * Evidence: The class callback MP04Controller::update points here;
 *   func_115BB0 is called when the timer is used up, func_0A5058 receives the
 *   timer value, and func_06F898 creates an object from the entry found by the
 *   key 0x0EC2F48F. What the three final steps and func_073660 draw or decide
 *   is only partly known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x158CF8; one complete USA placement
 */

/* LEVEL_19.REL:0x158CF8 */
typedef struct Rec {
    char pad_00[0x24];
    unsigned int key_24;
    char pad_28[0x1C];
} Rec;

typedef struct Table {
    char pad_00[0x34];
    Rec *recs_34;
    unsigned int count_38;
} Table;

typedef struct Child {
    char pad_00[0x64];
    unsigned int flags;
} Child;

typedef struct State {
    Child *child;
    char pad_04[8];
    int w0C;
    float f10;
} State;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char b45;
    char pad_46[0x12];
    State *state;
} Obj;

typedef struct Marker {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Marker;

extern Table *D_001B5A20;
extern Marker *D_001BEFD0;
extern unsigned int D_001BEFD4;
extern char D_001CDE80[];

extern int func_1135E0(void);
extern void func_0A5058(int a, float f);
extern void func_115BB0(int a, int b, int c, int d);
extern void func_073660(Obj *o, Marker *m, int *out, int a, int b, int c, int d, int e, float f0, float f1, float f2, float f3);
extern Child *func_06F898(Rec *r, unsigned int key, char *tbl, int flag);
extern void func_159030(Obj *o);
extern void func_1591D0(Obj *o);
extern void func_159670(Obj *o);

static __inline__ float *Max(float *a, float *b)
{
    return *a < *b ? b : a;
}

static __inline__ Rec *Find(Table *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count_38; i++) {
        if (table->recs_34[i].key_24 == key) {
            return &table->recs_34[i];
        }
    }
    return 0;
}

static __inline__ Child *Spawn(unsigned int key, char *tag, int flags)
{
    Rec *rec = Find(D_001B5A20, key);

    if (rec == 0) {
        return 0;
    }
    return func_06F898(rec, key, tag, flags);
}

static __inline__ void CountDown(float *timer, float dt)
{
    float zero;

    *timer -= dt;
    zero = 0.0f;
    *timer = *Max(&zero, timer);
}

static __inline__ void PlaceMarker(Obj *o, Marker *m, int *out)
{
    if (m != 0) {
        func_073660(o, m, out, 0, 0, 0, 0, 1, m->f14, m->f18, m->f1C, m->f20);
    }
}

void func_158CF8(Obj *o, float dt)
{
    State *st = o->state;

    CountDown(&st->f10, dt);
    if (func_1135E0() != 0) {
        func_0A5058(0x1E, st->f10);
        if (st->f10 <= 0.0f) {
            func_115BB0(1, 0, 0x5A, 1);
            return;
        }
    }
    if (st->child != 0 && (st->child->flags & 6) != 0) {
        st->child = 0;
    }
    if (o->b45 != 4 && st->child == 0) {
        if (st->w0C == 0) {
            PlaceMarker(o, D_001BEFD0, &st->w0C);
        }
        D_001BEFD4++;
        if (D_001BEFD4 >= 4) {
            st->child = Spawn(0x0EC2F48F, D_001CDE80, 0xFF);
        }
    }
    func_159030(o);
    func_1591D0(o);
    func_159670(o);
}
