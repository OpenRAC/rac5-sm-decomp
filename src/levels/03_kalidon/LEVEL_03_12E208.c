/* RAC5 role
 * Symbol: func_12E208
 * Name: InitLaunchedObject
 * Kind: inferred
 * Subsystem: Level objects / Projectiles
 * Confidence: medium
 * Behavior: Clears the object's state fields, copies the given matrix, then
 *   replaces its rotation rows with the given axes, negating the third one.
 *   Stores the launch vector and sets the target point at +0x98 to six times
 *   that vector plus the object position and the offset in D_00231180. Finally
 *   starts the shared effect D_0021F5B4 on the source matrix when that effect
 *   exists.
 * Evidence: func_0807B0 receives the effect record's four floats and the
 *   address of the object's handle field at +0xC0. Reading the vector as a
 *   launch direction and the result as a target point is an inference from the
 *   scale and the added position.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x12E208; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x12E208 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct {
    char pad0[0x40];
    Mat mat;
    int w80;
    int w84;
    Vec3 launch;
    char pad94[4];
    Vec3 vel;
    char padA4[0xC0 - 0xA4];
    char slot[6];
    unsigned char bC6;
    char padC7;
    unsigned char bC8;
    unsigned char bC9;
} Obj;

typedef struct {
    Vec3 row0;
    float pad0;
    Vec3 row1;
    float pad1;
    Vec3 row2;
} Axes;

typedef struct {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Fx;

extern Vec3 D_00231180;
extern Fx *D_0021F5B4[1];

extern void func_0807B0(Mat *m, Fx *fx, void *slot, int a, int b, int c, int d, int e, float f0, float f1, float f2, float f3);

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

static __inline__ void Add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Neg3(Vec3 *d, Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ void Spawn(Mat *m, void *slot, Fx *rec)
{
    if (rec != 0)
        func_0807B0(m, rec, slot, 0, 0, 0, 0, 1, rec->f14, rec->f18, rec->f1C, rec->f20);
}

void func_12E208(Obj *o, Mat *m, Axes *b, Vec3 *v)
{
    Vec3 g;
    Vec3 p;

    o->bC6 = 0;
    o->bC9 = 0;
    o->bC8 = 0;
    o->w80 = 0;
    o->w84 = 0;
    CopyMat(o->mat.m, m->m);
    Copy3(&o->launch, v);
    Neg3((Vec3 *)&o->mat.m[4], &b->row2);
    Copy3((Vec3 *)&o->mat.m[8], &b->row1);
    Copy3((Vec3 *)&o->mat.m[0], &b->row0);
    Copy3(&g, &D_00231180);
    Add3(&p, (Vec3 *)&o->mat.m[12], &g);
    Scale3(&o->vel, &o->launch, 6.0f);
    Add3(&o->vel, &o->vel, &p);
    Spawn(m, o->slot, D_0021F5B4[0]);
}
