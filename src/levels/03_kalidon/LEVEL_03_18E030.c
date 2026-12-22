/* RAC5 role
 * Symbol: func_18E030
 * Name: ActivateLevelHooks
 * Kind: descriptive
 * Subsystem: Level 03 / Lvl3Hooks
 * Confidence: high
 * Behavior: Turns the offsets in the object's record into addresses and
 *   returns 0 when a required one is missing or refers to an empty object. It
 *   also resolves 17 optional references and clears one flag bit in eight
 *   tracks. It stores the squared horizontal length of the first path segment
 *   and resets its timers. It returns 1 when a saved byte is zero; otherwise
 *   it moves one linked object to its own path start, sets its state and a
 *   flag on a second object, and returns 0.
 * Evidence: The class callback table names this body Lvl3Hooks::activate.
 *   func_18EE88 resolves an offset only when its target is active, and
 *   func_0272E8 reads a masked byte of the saved table. What the hooked
 *   objects are is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18E030; one complete USA placement
 */

/* LEVEL_03.REL:0x18E030 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Point;

typedef struct {
    char pad00[4];
    Point *points;
} Path;

typedef struct {
    char pad00[0x0C];
    Path *path;
} PartData;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x45 - 0x3C];
    unsigned char state;
    char pad46[0x54 - 0x46];
    PartData *data;
    char pad58[0x64 - 0x58];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    float timer;
} Part;

typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Track;

typedef union {
    int offset;
    Part *part;
    Path *path;
    Track *track;
} Ref;

typedef struct {
    Ref r00;
    Ref mover;
    Ref marker;
    Ref path;
    float length_sq;
    int w14;
    Ref a[8];
    Ref b[4];
    Ref c[8];
    Ref d[6];
    Ref tracks[8];
    Ref rA0;
    int wA4;
    Ref rA8;
    Ref rAC;
} Record;

typedef struct {
    char pad00[0x54];
    Record *record;
    char pad58[0x70 - 0x58];
    float timer;
    char pad74[2];
    unsigned char b76;
} Obj;

extern int D_0021F414;
extern int func_18EE88(Ref *ref);
extern int func_0272E8(int offset, unsigned char mask);

static __inline__ int Fix(Ref *r)
{
    int v = r->offset;

    if (v == 0)
        return 0;
    r->offset = D_0021F414 + v;
    return 1;
}

static __inline__ int Resolve(Ref *r)
{
    int v = r->offset;
    char *p;

    if (v == 0)
        return 0;
    p = (char *)(D_0021F414 + v);
    if (*(int *)(p + 0x40) == 0) {
        r->offset = 0;
        return 0;
    }
    r->offset = (int)p;
    return 1;
}

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

int func_18E030(Obj *o)
{
    Record *r = o->record;
    Ref *a;
    Ref *b;
    Ref *c;
    Ref *d;
    Ref *tracks;
    unsigned int i;
    float delta[3];
    Part *part;
    Point *pts;

    if (!Fix(&r->r00))
        return 0;
    a = r->a;
    b = r->b;
    c = r->c;
    d = r->d;
    tracks = r->tracks;
    for (i = 0; i < 8; i++) {
        if (i < 6)
            func_18EE88(&a[i]);
        if (i < 2)
            func_18EE88(&b[i]);
        if (i < 6)
            func_18EE88(&c[i]);
        if (i < 3)
            func_18EE88(&d[i]);
        if (!Fix(&tracks[i]))
            return 0;
        tracks[i].track->flags &= 0xFE;
    }
    if (!Resolve(&r->mover))
        return 0;
    if (!Resolve(&r->marker))
        return 0;
    Resolve(&r->rA0);
    Resolve(&r->rA8);
    if (!Fix(&r->rAC))
        return 0;
    Fix(&r->path);
    pts = r->path.path->points;
    delta[0] = pts[1].x - pts[0].x;
    delta[2] = pts[1].z - pts[0].z;
    r->length_sq = delta[0] * delta[0] + delta[2] * delta[2];
    o->timer = 0.0f;
    r->w14 = 0;
    o->b76 = 0x20;
    r->wA4 = 0;
    if (func_0272E8(0x30, 0xFF) != 0) {
        part = r->mover.part;
        Copy3(part->pos, &part->data->path->points[0].x);
        part->state = 1;
        part->timer = 0.0f;
        r->marker.part->flags |= 0x10;
        return 0;
    }
    return 1;
}
