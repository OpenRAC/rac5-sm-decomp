/* RAC5 role
 * Symbol: func_167260
 * Name: UpdateWaitForPlayerArea
 * Kind: descriptive
 * Subsystem: Moby / CBWaitForPlayerArea
 * Confidence: high
 * Behavior: Arms itself once the global object is inside the first volume.
 *   Then records for eight tracked objects whether each is inside the second
 *   volume, and notifies an object that has just entered and is at least 4
 *   units from the global object on the ground plane.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the update callback of CBWaitForPlayerArea.
 *   func_08B060 is a point-in-volume test and its result is kept per entry to
 *   detect the change. Objects in state 0x15 and empty entries clear the byte.
 *   The squared distance is compared with 16.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x167260; one complete USA placement
 */

/* LEVEL_02.REL:0x167260 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x45 - 0x40];
    unsigned char state;
} Moby;

typedef struct {
    Moby *moby;
    char pad04[0x18];
} Slot;

typedef struct {
    char pad00[0x54];
    Slot *slots;
} Group;

typedef struct {
    Group *group;
    int w4;
    int w8;
} Cfg;

typedef struct {
    char pad00[0x45];
    unsigned char armed;
    char pad46[0x54 - 0x46];
    Cfg *cfg;
    unsigned char *flags;
} Obj;

extern Moby D_0024C650;
extern int func_08B060(int a, Vec4 *p);
extern void func_1698B8(Moby *e, int a, int b);

static __inline__ Vec4 *PosOf(Moby *m)
{
    return &m->pos;
}

void func_167260(Obj *o)
{
    Cfg *cfg;
    unsigned char *flags;
    unsigned char *fp;
    unsigned int i;
    Moby *e;
    unsigned int off;
    Vec4 *anchor;
    Vec4 *p;
    unsigned char prev;
    int v;
    float dx;
    float dz;

    anchor = PosOf(&D_0024C650);
    cfg = o->cfg;
    flags = o->flags;
    if (o->armed == 0) {
        if (func_08B060(cfg->w8, anchor) == 0)
            return;
        o->armed = 1;
    }
    fp = flags;
    for (i = 0; i < 8; i++, fp++) {
        off = (unsigned char)i * sizeof(Slot);
        e = ((Slot *)((char *)cfg->group->slots + off))->moby;
        if (e != 0 && e->state != 0x15) {
            p = PosOf(e);
            prev = *fp;
            v = func_08B060(cfg->w4, p);
            *fp = v;
            if ((v & 0xFF) != 0 && prev == 0) {
                dx = p->x - anchor->x;
                dz = p->z - anchor->z;
                if (dx * dx + dz * dz >= 16.0f)
                    func_1698B8(e, e->state, 3);
            }
        } else {
            *fp = 0;
        }
    }
}
