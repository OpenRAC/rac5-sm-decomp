/* RAC5 role
 * Symbol: func_14F6F0
 * Name: UpdateButton
 * Kind: descriptive
 * Subsystem: Objects / Button
 * Confidence: high
 * Behavior: Per-frame update of a button. When its settings ask for a
 *   companion object it finds the class record by name hash and creates the
 *   companion once, or clears the request if that fails. It follows the parent
 *   node, moves the companion to the same position, and moves a press timer
 *   between 0 and 1 by 0.1333 per frame; at each end func_14F9C0 decides if
 *   the state byte flips.
 * Evidence: Class callback Button::update. func_078FF0 returns the created
 *   object, func_14F980 receives the scale 1 and func_14FAD0 runs after the
 *   position is set. The hash names of the class and of the mode byte are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x14F6F0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x14F6F0 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x30];
    float pos_30[3];
} Node;

typedef struct {
    char pad_00[0x24];
    unsigned int hash_24;
    char pad_28[0x44 - 0x28];
} Item;

typedef struct {
    char pad_00[0x34];
    Item *items_34;
    unsigned int count_38;
} Table;

typedef struct {
    Node *parent_00;
    unsigned char on_04;
    unsigned char flag_05;
    unsigned char mode_06;
    char pad_07;
} Info;

typedef struct {
    char pad_00[0x18];
    float off_18[3];
    Node *comp_24;
    unsigned char id_28;
} Ext;

struct Obj {
    char pad_00[0x30];
    float pos_30[3];
    char pad_3C[0x45 - 0x3C];
    unsigned char state_45;
    char pad_46[0x54 - 0x46];
    Info *info_54;
    Ext *ext_58;
    char pad_5C[0x70 - 0x5C];
    float timer_70;
};

extern float fabsf(float x);
extern Table *D_001F0890;
extern Node *func_078FF0(Item *e, unsigned int key, Obj *o, int flags);
extern void func_14F980(Obj *o, float f);
extern void func_14FAD0(Obj *o);
extern int func_14F9C0(Obj *o);

static __inline__ Item *Find(unsigned int hash)
{
    Table *t;
    unsigned int i;

    t = D_001F0890;
    for (i = 0; i < t->count_38; i++) {
        if (t->items_34[i].hash_24 == hash) {
            return &t->items_34[i];
        }
    }
    return 0;
}

static __inline__ void Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ long Near(float a, float b)
{
    unsigned char near;

    near = fabsf(a - b) <= 1e-05f;
    return near;
}

void func_14F6F0(Obj *o)
{
    Info *in;
    Ext *e;
    Item *it;
    Node *p;
    Node *c;

    in = o->info_54;
    e = o->ext_58;
    if (in->on_04 != 0) {
        if (e->comp_24 == 0) {
            it = Find(0x69657FF4u);
            if (it == 0)
                p = 0;
            else
                p = func_078FF0(it, 0x31E27E77u, o, 0xFF);
            e->comp_24 = p;
            if (p == 0)
                in->on_04 = 0;
        }
    }
    if (in->mode_06 == 0 && in->flag_05 != 0 && e->id_28 != o->state_45)
        in->mode_06 = 1;
    func_14F980(o, 1.0f);
    if (in->parent_00 != 0) {
        Add3(o->pos_30, in->parent_00->pos_30, e->off_18);
        c = e->comp_24;
        if (c != 0) {
            Copy3(c->pos_30, o->pos_30);
        }
        func_14FAD0(o);
    }
    if (o->state_45 == 1) {
        o->timer_70 = o->timer_70 + 0.13333334f;
        if (1.0f < o->timer_70)
            o->timer_70 = 1.0f;
        if (Near(o->timer_70, 1.0f) && func_14F9C0(o) != 0)
            o->state_45 = 0;
    } else if (o->state_45 == 0) {
        o->timer_70 = o->timer_70 - 0.13333334f;
        if (o->timer_70 < 0.0f)
            o->timer_70 = 0.0f;
        if (Near(o->timer_70, 0.0f) && func_14F9C0(o) != 0)
            o->state_45 = 1;
    }
}
