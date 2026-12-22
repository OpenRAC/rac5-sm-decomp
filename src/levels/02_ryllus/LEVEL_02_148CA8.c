/* RAC5 role
 * Symbol: func_148CA8
 * Name: UpdateAreaCam
 * Kind: descriptive
 * Subsystem: Moby / AreaCam
 * Confidence: high
 * Behavior: Waits until the global object is inside the first volume. While
 *   it stays inside, issues five calls that apply the record's four camera
 *   values. When it leaves, waits about ten frames and starts over.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the update callback of AreaCam. func_08B060 is a
 *   point-in-volume test, given the position at +0x30 of D_0024C650. Four of
 *   the calls pass a record value with 0.7, which looks like a blend factor.
 *   Which camera setting each call controls is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x148CA8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x148CA8 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Rec {
    void *probe_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
} Rec;

typedef struct Obj {
    char pad00[0x45];
    unsigned char state_45;
    char pad46[0xE];
    Rec *rec_54;
    char pad58[0x18];
    float timer_70;
} Obj;

typedef struct Moby {
    char pad00[0x30];
    Vec4 pos;
} Moby;

extern Moby D_0024C650;

static __inline__ Vec4 *PosOf(Moby *m)
{
    return &m->pos;
}

extern int func_08B060(void *probe, void *v);
extern void func_0033D0(float a, float b);
extern void func_0036E8(float x, int first, float y, int second);
extern void func_003718(float x, int first, float y, int second);
extern void func_003838(float x, int first, float y, int second);
extern void func_003888(void *first, void *second, float x, float y);

void func_148CA8(Obj *o)
{
    Rec *r;
    Vec4 v;
    Vec4 *p;
    float t;
    float k;

    r = o->rec_54;
    switch (o->state_45) {
    case 0:
        if (func_08B060(r->probe_00, PosOf(&D_0024C650)) != 0) {
            o->state_45 = 1;
        }
        break;
    case 1:
        k = 0.7000000476837158f;
        p = PosOf(&D_0024C650);
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        func_0033D0(0.0f, 0.0f);
        func_0036E8(r->f_08, 10, k, 0);
        func_003718(r->f_0C, 10, k, 0);
        func_003838(r->f_04, 10, k, 0);
        func_003888((void *)10, 0, r->f_10, k);
        if (func_08B060(r->probe_00, &v) == 0) {
            o->state_45 = 2;
            o->timer_70 = 10.000199317932129f;
        }
        break;
    case 2:
        t = o->timer_70 - 1.0f;
        o->timer_70 = t;
        if (t <= 0.0f) {
            o->state_45 = 0;
        }
        break;
    default:
        break;
    }
}
