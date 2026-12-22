/* RAC5 role
 * Symbol: func_1AF990
 * Name: StupidDoor_Activate
 * Kind: descriptive
 * Subsystem: Objects / Door
 * Confidence: high
 * Behavior: Activates a door that is still in state 0 or 1. It relocates the
 *   offset of the track data, turns the duration into a rate per frame, clears
 *   the collision record and registers the bounds of the door in one of two
 *   pools according to its size. It then puts the door in its first or second
 *   position depending on the old state. Returns 0 when the state is higher or
 *   there is no track data.
 * Evidence: The class callback table lists this address as the activate
 *   method of StupidDoor. func_1B0170 copies one of two stored positions and
 *   sets state 3 or 4, func_07F460 fetches the two corners and func_092C68
 *   adds them to a pool.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AF990; one complete USA placement
 */

/* LEVEL_05.REL:0x1AF990 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char b_0E;
    unsigned char pool_0F;
    Obj *owner_10;
    int w_14;
} Node;

typedef struct {
    int offset_00;
    float duration_04;
} Track;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char state_45;
    char pad_46[0xE];
    Track *track_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xC];
    unsigned char b_74;
    unsigned char b_75;
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern int D_001F5E14;
extern Entry D_0021B3F8[];
extern void *memset(void *p, int c, unsigned int n);
extern void func_1B0170(Obj *o, int flag);
extern int func_07F460(Vec4 *a, Vec4 *b, Obj *o);
extern void func_092C68(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ void Register(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->pool_0F = idx;
    func_092C68(&D_0021B3F8[idx], n, a, b, fl);
}

static __inline__ int IsLarge(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ int Relocate(int *p)
{
    int v = *p;

    if (v == 0) {
        return 0;
    }
    *p = D_001F5E14 + v;
    return 1;
}

int func_1AF990(Obj *o)
{
    Track *track;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;

    track = o->track_54;
    n = o->node_58;
    if (o->state_45 >= 2) {
        return 0;
    }
    if (!Relocate(&track->offset_00)) {
        return 0;
    }
    track->duration_04 = 1.0f / (track->duration_04 * 30.0f);
    memset(n, 0, 0x18);
    n->b_0E = 2;
    n->owner_10 = o;
    n->w_14 = 0;
    n->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    fl = (o->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (func_07F460(&p0, &p1, o)) {
        Register(n, &p0, &p1, fl, IsLarge(&p0, &p1));
    }
    o->b_76 = 0x2D;
    o->b_77 = 0x2D;
    func_1B0170(o, o->state_45 == 0);
    return 1;
}
