/* RAC5 role
 * Symbol: func_20D120
 * Name: StepObjectsWithSharedTransform
 * Kind: descriptive
 * Subsystem: Object update / Shared transform
 * Confidence: high
 * Behavior: Builds a matrix from three basis rows and an origin, swapping
 *   the last two axes and negating one. Optionally creates the listed objects
 *   from it, then points each object at the matrix and steps it.
 * Evidence: func_0F3A78 allocates objects and fills them from the source
 *   position. func_0F3BB8 steps a fade and can copy a vector from the matrix.
 *   The matrix is on the stack, so the stored pointer is valid only during
 *   this call.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20D120; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20D120 */
struct Mat {
    float m[16];
};

struct Item {
    char pad00[0x40];
    struct Mat *mat;
};

struct Cfg {
    char pad00[0x2C];
    unsigned int count;
};

extern int func_0F3A78(struct Item **, struct Cfg *, struct Mat *, int, int, int);
extern void func_0F3BB8(struct Item *);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Neg3(float *d, float *s)
{
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
}

void func_20D120(float (*b)[4], float *org, struct Item **list, struct Cfg *cfg, int flag)
{
    struct Mat M;
    unsigned int i;
    struct Item *o;

    Neg3(&M.m[4], b[2]);
    Copy3(&M.m[8], b[1]);
    Copy3(&M.m[0], b[0]);
    Copy3(&M.m[12], org);
    M.m[15] = 1.0f;
    M.m[3] = 0.0f;
    M.m[7] = 0.0f;
    M.m[11] = 0.0f;
    if (flag != 0) {
        func_0F3A78(list, cfg, &M, 1, 1, 0);
    }
    for (i = 0; i < cfg->count; i++) {
        o = list[i];
        if (o != 0) {
            o->mat = &M;
            func_0F3BB8(o);
        }
    }
}
