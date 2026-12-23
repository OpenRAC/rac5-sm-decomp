/* RAC5 role
 * Symbol: func_16FD30
 * Name: GetBoxByKind
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes a box around an object. Both corners start at the
 *   middle of its bounding box, the height of the kind of the object is added
 *   above or below, and the box grows by 1 unit on every side. Returns 1, or 0
 *   when the object has no bounds.
 * Evidence: func_07B5F8 writes the middle of the bounds and returns whether
 *   there are any. D_001F68C0 is a table with one height for each kind. No
 *   direct caller is known; the use of the box is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x16FD30; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x16FD30 */
struct Rec {
    char pad00[0x21];
    unsigned char b21;
};

struct Obj {
    char pad00[0x58];
    struct Rec *rec;
};

struct Ent {
    char pad00[0x10];
    float f10;
    char pad14[0xC];
};

extern struct Ent D_001F68C0[];
extern int func_07B5F8(float *out, struct Obj *o);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

int func_16FD30(float *lo, float *hi, struct Obj *o)
{
    float v[3];
    struct Rec *rec;
    float t;

    rec = o->rec;
    if (func_07B5F8(v, o) == 0) {
        return 0;
    }
    Copy3(lo, v);
    Copy3(hi, v);
    t = D_001F68C0[rec->b21].f10;
    if (0.0f < t) {
        hi[1] = v[1] + t;
    } else {
        lo[1] = lo[1] + t;
    }
    lo[0] = lo[0] - 1.0f;
    lo[1] = lo[1] - 1.0f;
    lo[2] = lo[2] - 1.0f;
    hi[0] = hi[0] + 1.0f;
    hi[1] = hi[1] + 1.0f;
    hi[2] = hi[2] + 1.0f;
    return 1;
}
