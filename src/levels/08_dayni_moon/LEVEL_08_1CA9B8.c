/* RAC5 role
 * Symbol: func_1CA9B8
 * Name: ActivateObstacleThresherBase
 * Kind: descriptive
 * Subsystem: Moby / ObstacleThresherBase
 * Confidence: high
 * Behavior: Initializes the object's record and resolves the configured
 *   target, returning 0 when it is missing or inactive. Copies the object's
 *   matrix to the target, moves the target to a fixed local point of the
 *   object, links the record back and returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of ObstacleThresherBase.
 *   func_137108 transforms the local point at D_00272720 by the object's
 *   matrix and writes the target's translation. The target is dropped when its
 *   word at +0x40 is zero.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1CA9B8; one complete USA placement
 */

/* LEVEL_08.REL:0x1CA9B8 */
typedef struct {
    float m[16];
} Mat;

typedef struct {
    Mat mat;
} Target;

typedef struct {
    char pad00[0x40];
    int w40;
} Entry;

typedef struct {
    Target *target;
} Cfg;

typedef struct {
    unsigned short id;
    unsigned char b2;
    char pad3;
    void *owner;
} Link;

typedef struct {
    int w0;
    int w4;
    Link link;
    int w10;
    int pad14;
} Rec;

typedef struct {
    float m[16];
    char pad40[0x54 - 0x40];
    Cfg *cfg;
    Rec *rec;
} Obj;

extern char D_00272730[];
extern char D_00272720[];
extern char *D_0024FC54;
extern void func_137108(float *pos, Obj *o, char *p);

static __inline__ void Copy16(float *dst, float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ int Resolve(Cfg *cfg)
{
    char *e;

    if (cfg->target == 0)
        return 0;
    e = D_0024FC54 + (int)cfg->target;
    if (((Entry *)e)->w40 == 0) {
        cfg->target = 0;
        return 0;
    }
    cfg->target = (Target *)e;
    return 1;
}

int func_1CA9B8(Obj *o)
{
    Rec *rec;
    Cfg *cfg;
    Target *t;

    rec = o->rec;
    rec->w0 = (int)D_00272730;
    rec->w4 = 1;
    cfg = o->cfg;
    if (Resolve(cfg) == 0)
        return 0;
    t = cfg->target;
    Copy16(t->mat.m, o->m);
    func_137108(&t->mat.m[12], o, D_00272720);
    {
        Link *l = &rec->link;

        l->b2 = 2;
        l->owner = o;
        l->id = 0xFFFF;
        rec->w10 = 0;
    }
    return 1;
}
