/* RAC5 role
 * Symbol: func_159AC0
 * Name: UpdateCowModel
 * Kind: inferred
 * Subsystem: Multiplayer level 04 / Cow
 * Confidence: medium
 * Behavior: Restores the object matrix from the copy kept in the object
 *   state and runs func_15A030. Unless object flag 0x20 is set it draws an
 *   effect of size 3 at a point 0.75 above the object, in all views. It then
 *   stores the current matrix back into the state and multiplies the object
 *   matrix by a uniform scale of 2 for display.
 * Evidence: This is the update slot of the MP04Cow class. func_08BEE8
 *   registers the effect with the flags in D_001BEFDC for each view enabled in
 *   D_001A55C4, func_1052A8 writes the three axes of a scale matrix and
 *   func_104488 combines it with the object matrix.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x159AC0; one complete USA placement
 */

/* LEVEL_19.REL:0x159AC0 */
typedef struct {
    float m[16];
} Mat;

typedef struct {
    char pad0[0x84];
    Mat mat;
} Node;

typedef struct Obj Obj;
struct Obj {
    Mat m;
    char pad40[0x58 - 0x40];
    Node *node;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
};

typedef struct {
    float x, y, z;
} Vec3;

extern unsigned int D_001A55C4;
extern unsigned int D_001BEFDC;

extern void func_15A030(Obj *o, float dt);
extern void func_08BEE8(Vec3 *pos, float f0, float f1, unsigned int flags, int a, int b);
extern void func_1052A8(float *r0, float *r1, float *r2, float a, float b, float c);
extern void func_104488(Obj *dst, float *m, Obj *src);

static __inline__ void CopyMat(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void SetViewMask(unsigned int mask)
{
    D_001A55C4 = mask;
}

static __inline__ void SpawnAbove(Obj *o, Vec3 *const p)
{
    float size = 3.0f;

    Copy3(&p->x, &o->m.m[12]);
    p->y = p->y + 0.75f;
    SetViewMask(0xFFFFFFFF);
    func_08BEE8(p, size, size, D_001BEFDC, 0x6645BB8D, 0);
}

static __inline__ void SetUnitRow(float *const t)
{
    t[0] = 0.0f;
    t[1] = 0.0f;
    t[2] = 0.0f;
    t[3] = 1.0f;
}

static __inline__ void Finish(Obj *o, Node *n, Vec3 *const p, float *const mat)
{
    if ((o->flags & 0x20) == 0)
        SpawnAbove(o, p);
    CopyMat(n->mat.m, o->m.m);
    func_1052A8(&mat[0], &mat[4], &mat[8], 2.0f, 2.0f, 2.0f);
    mat[11] = 0.0f;
    mat[7] = 0.0f;
    mat[3] = 0.0f;
    SetUnitRow(&mat[12]);
    func_104488(o, mat, o);
}

void func_159AC0(Obj *o, float dt)
{
    Node *n;
    Vec3 p;
    float mat[16];

    n = o->node;
    CopyMat(o->m.m, n->mat.m);
    func_15A030(o, dt);
    Finish(o, n, &p, mat);
}
