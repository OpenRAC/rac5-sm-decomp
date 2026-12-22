/* RAC5 role
 * Symbol: func_162B98
 * Name: BotFlingerArm::update
 * Kind: descriptive
 * Subsystem: Actors / Bot flinger
 * Confidence: high
 * Behavior: Runs the handler that belongs to the current mode of the arm.
 *   Modes 3, 4, 6, 8 and 9 move to mode 7 or 1 once their movement or
 *   animation reports that it is finished. In mode 8 it also refreshes the
 *   collision proxy until the animation ends and then unlinks it. In mode 9 it
 *   calls the hit callback of every object found around the hand, except its
 *   own body.
 * Evidence: The class table names this slot BotFlingerArm::update.
 *   func_01C068 fills a list of up to four objects near the hand, whose model
 *   callback is called with strength 0.7, func_098668 files the proxy in the
 *   D_00249EF8 grid, and func_163018 changes the mode. The names of the single
 *   modes are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x162B98; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x162B98 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct Arm Arm;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    int (*hit)(Arm *o, int kind, int amount, Vec4 *from, int unused, Arm *source, float strength);
    char pad24[0x1B];
    unsigned char kind;
} Model;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Arm *owner;
    struct Proxy **link;
} Proxy;

typedef struct State {
    Proxy proxy;
    char pad18[0x3C];
    Vec4 hand;
    Arm *body;
} State;

struct Arm {
    char pad00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern Grid D_00249EF8[];

extern int func_01C068(Arm **out, int max, Vec4 *pos, int a, int b, int c, int d, float radius);
extern int func_07FF30(Arm *o, int flag);
extern int func_0851A0(Vec4 *low, Vec4 *high, Arm *o);
extern void func_098668(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_163018(Arm *o, int from, int to);
extern void func_1633E0(Arm *o);
extern void func_163498(void);
extern void func_1634A0(Arm *o);
extern int func_1639F8(Arm *o);
extern void func_163D60(Arm *o);

static __inline__ void SetMode(Arm *o, int mode)
{
    func_163018(o, o->mode, mode);
}

static __inline__ void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static __inline__ int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_098668(&D_00249EF8[grid], p, low, high, flags);
}

static __inline__ unsigned int ProxyFlags(Arm *o)
{
    unsigned int bits;
    unsigned int keep;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    bits = keep | 1;
    if (part->w0C != 0)
        bits = keep | 0x81;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0851A0(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

static __inline__ void Strike(State *state)
{
    Arm *found[4];
    Arm *body;
    int count;
    int i;

    count = func_01C068(found, 4, &state->hand, 0x129, 0x101, 0x8002, 1, 0.3f);
    body = state->body;
    for (i = 0; i < count; i++) {
        Arm *o = found[i];
        int (*hit)(Arm *, int, int, Vec4 *, int, Arm *, float) = o->model->hit;

        if (o != body && hit != 0)
            hit(o, 2, 1, &body->pos, 0, body, 0.7f);
    }
}

void func_162B98(Arm *o)
{
    State *state = o->state;
    unsigned char mode;

    if (o->mode == 0)
        func_1633E0(o);
    mode = o->mode;
    if (mode == 1) {
        ((void (*)(Arm *o))func_163498)(o);
    } else if (mode == 2) {
        func_1634A0(o);
    } else if (mode == 4) {
        if (func_1639F8(o))
            SetMode(o, 1);
    } else if (mode == 3) {
        if (func_1639F8(o))
            SetMode(o, 7);
    } else if (mode == 6) {
        if (func_07FF30(o, 0))
            SetMode(o, 1);
    } else if (mode == 5) {
        func_163D60(o);
    } else if (mode == 8) {
        if (func_07FF30(o, 0)) {
            Unlink(&state->proxy);
            SetMode(o, 1);
        } else {
            UpdateProxy(&state->proxy, ProxyFlags(o));
        }
    } else if (mode == 9) {
        Strike(state);
        if (func_07FF30(o, 0))
            SetMode(o, 1);
    }
}
