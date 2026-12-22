/* RAC5 role
 * Symbol: func_18F3C8
 * Name: ApplyBlendedSegmentRow
 * Kind: descriptive
 * Subsystem: Object placement / Segment blend
 * Confidence: medium
 * Behavior: Projects the object position on a ground line that starts at a
 *   point derived from one keyed row and clamps the resulting fraction to the
 *   range 0 to 1. It blends the first three values of row idx of the two
 *   tables of the segment by that fraction and hands the blended vector to
 *   func_18F158 together with the last argument.
 * Evidence: func_1129B8 returns the line fraction for the four two-component
 *   points built here, and func_18F158 receives the object and the blended
 *   vector. What the table rows hold in the level is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18F3C8; one complete USA placement
 */

/* LEVEL_01.REL:0x18F3C8 */
typedef struct Seg Seg;
typedef struct Table Table;
typedef struct Info Info;
typedef struct Obj Obj;

struct Table {
    char pad[4];
    float *rows;
};

struct Seg {
    float x;
    float z;
    char pad[0x18 - 8];
    Table *a;
    Table *b;
};

struct Obj {
    char pad0[0x30];
    float x;
    char pad1[4];
    float z;
    char pad2[0x54 - 0x3C];
    Seg *seg;
    char *info;
};

extern float func_1129B8(float *a, void *b, float *c, float *d);
extern void func_18F158(Obj *o, float *v, float t);

static __inline__ float *ClampRef(float *v, float *lo, float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

void func_18F3C8(Obj *o, unsigned char idx, float t)
{
    float a[4];
    float b[4];
    float d[4];
    float res[4];
    float *row;
    float *row2;
    float r;
    float lo;
    float hi;
    float c;
    Seg *s;

    s = o->seg;
    row = s->a->rows + idx * 4;
    a[0] = row[0];
    a[1] = row[2];
    b[0] = o->x;
    b[1] = o->z;
    d[0] = s->x - o->x;
    d[1] = s->z - o->z;
    r = func_1129B8(a, o->info + idx * 0x18 + 0x10, b, d);
    lo = 0.0f;
    hi = 1.0f;
    r = *ClampRef(&r, &lo, &hi);
    c = r;
    row2 = s->b->rows + idx * 4;
    res[0] = (1.0f - c) * row[0];
    res[1] = (1.0f - c) * row[1];
    res[2] = (1.0f - c) * row[2];
    res[0] = res[0] + row2[0] * c;
    res[1] = res[1] + row2[1] * c;
    res[2] = res[2] + row2[2] * c;
    func_18F158(o, res, t);
}
