/* RAC5 role
 * Symbol: func_1B9D08
 * Name: StorePathEndPose
 * Kind: descriptive
 * Subsystem: Object movement / Paths
 * Confidence: high
 * Behavior: Sets flag 4 on the object's group record when a group is present
 *   and runs the setup helper. Stores the X and Z of the last path point and
 *   the unit ground direction from the previous point, then sets the state
 *   byte to 15.
 * Evidence: The path count is a halfword at +0x14 and points are 16 bytes.
 *   The last two points are read without checking that the path has two. A
 *   nearly zero direction is stored without normalization.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1B9D08; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1B9D08 */
struct Rec {
    char pad_00[0x18];
    unsigned char b_18;
    char pad_19[3];
};

struct Pt {
    float x;
    float y;
    float z;
    float w;
};

struct Path {
    char pad_00[4];
    struct Pt *pts_04;
    char pad_08[0x14 - 0x08];
    unsigned short h_14;
};

struct Grp {
    char pad_00[0x58];
    struct Rec *recs_58;
};

struct Ctl {
    char pad_00[0x2C];
    struct Grp *g_2C;
    char pad_30[0x38 - 0x30];
    struct Path *path_38;
};

struct St {
    char pad_00[0x30];
    float v_30[4];
    char pad_40[0x60 - 0x40];
    unsigned char b_60;
    char pad_61[2];
    unsigned char b_63;
};

struct Obj {
    char pad_00[0x30];
    char b_30[0x24];
    struct Ctl *c_54;
    struct St *s_58;
};

extern float sqrtf(float x);
extern int func_014058(char *p, int a, int b, float f);

void func_1B9D08(struct Obj *o)
{
    struct Ctl *c;
    struct St *s;
    struct Path *t;
    struct Pt *last;
    struct Pt *prev;
    float d[2];
    float len2;
    float len;
    float one;
    float *w;
    float lx;
    float lz;
    float dx;
    float dz;
    int n;
    int off;
    struct Rec *r;

    c = o->c_54;
    s = o->s_58;
    if (c->g_2C != 0) {
        off = s->b_60 * 0x1C;
        r = (struct Rec *) ((char *) c->g_2C->recs_58 + off);
        r->b_18 |= 4;
    }
    func_014058(o->b_30, 0, 1, 0.1f);
    t = c->path_38;
    n = t->h_14;
    last = &t->pts_04[n - 1];
    prev = &t->pts_04[n - 2];
    d[0] = last->x - prev->x;
    d[1] = last->z - prev->z;
    len2 = d[0] * d[0] + d[1] * d[1];
    if (!(len2 < 2.38418579e-07f)) {
        one = 1.0f;
        len = sqrtf(len2);
        len2 = one / len;
        d[0] = len2 * d[0];
        d[1] = len2 * d[1];
    }
    w = s->v_30;
    lx = last->x;
    lz = last->z;
    dx = d[0];
    dz = d[1];
    w[0] = lx;
    w[1] = lz;
    w[2] = dx;
    w[3] = dz;
    s->b_63 = 15;
}
