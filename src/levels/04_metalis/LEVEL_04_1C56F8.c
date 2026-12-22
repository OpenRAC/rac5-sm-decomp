/* RAC5 role
 * Symbol: func_1C56F8
 * Name: FindObjectUnderfoot
 * Kind: descriptive
 * Subsystem: Collision / Ground probe
 * Confidence: medium
 * Behavior: Probes downward from a point slightly behind and 0.2 above an
 *   object, while the object's own collision nodes are excluded, and unlinks
 *   its second node afterwards. The probed height, or zero when nothing is
 *   hit, is written to the output. It returns the object that was hit, or 0
 *   for plain geometry, for no hit and for one excluded model.
 * Evidence: func_0201F0 fills the height and the hit record; the start point
 *   subtracts an eighth of the velocity and adds the position; bit 8 of both
 *   nodes is set around the call; the excluded model is recognized by the tag
 *   0xF72A11E0. The identity of that model is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C56F8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C56F8 */
typedef struct { float x, y, z, w; } V3;
struct Rec {
    char pad_00[0x20];
    unsigned int tag;
    char pad_24[0x34 - 0x24];
};
struct Tbl {
    char pad_00[4];
    struct Rec *recs;
};
struct Target {
    char pad_00[0x40];
    struct Tbl *tbl;
    unsigned char idx;
};
struct Hit {
    char pad_00[0x10];
    struct Target *target;
    int kind;
};
struct Flags {
    char pad_00[0xC];
    short fl;
    char pad_0e[0x58 - 0xE];
};
struct Col {
    char pad_00[0xC];
    short fl;
    char pad_0e[0x18 - 0xE];
    struct Col *child;
    char pad_1c[0x58 - 0x1C];
    struct Flags *flags;
};
struct Obj {
    char pad_00[0x20];
    float vel[4];
    float pos[3];
    char pad_3c[0x58 - 0x3C];
    struct Col *col;
};

static __inline__ void Scale3(V3 *d, float *s, float k)
{
    d->x = s[0] * k;
    d->y = s[1] * k;
    d->z = s[2] * k;
}

static __inline__ void Add3(V3 *d, float *s)
{
    d->x = d->x + s[0];
    d->y = d->y + s[1];
    d->z = d->z + s[2];
}

extern float D_00249F04[1];
extern int func_0201F0(V3 *height, struct Hit *hit, V3 *p, int a, int b, float f);

struct Target *func_1C56F8(struct Obj *o, float *out)
{
    struct Col *c;
    struct Hit hit;
    V3 p;
    V3 height;
    float zero = 0.0f;
    unsigned char ok;
    int kind;

    c = o->col;
    hit.kind = 0;
    hit.target = 0;
    height.x = zero;
    Scale3(&p, o->vel, -0.125f);
    p.y = p.y + 0.2f;
    Add3(&p, o->pos);
    if (c->child != 0) {
        c->child->flags->fl |= 8;
    }
    c->fl |= 8;
    ok = func_0201F0(&height, &hit, &p, 8, 0, p.y - D_00249F04[0]);
    c->fl &= ~8;
    if (c->child != 0) {
        c->child->flags->fl &= ~8;
        c->child = 0;
    }
    kind = hit.kind;
    if (ok) {
        if (kind == 2) {
            if (hit.target->tbl->recs[hit.target->idx].tag == 0xF72A11E0u) {
                *out = zero;
                return 0;
            }
            *out = height.x;
            return hit.target;
        }
        *out = height.x;
        return 0;
    }
    *out = zero;
    return 0;
}
