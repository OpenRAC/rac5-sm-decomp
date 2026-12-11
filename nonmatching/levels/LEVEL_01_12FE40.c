/* USA LEVEL_01:12FE40, 536-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 536
 * bytes, 134 of 134 words with the array declaration below; 39 of 134 with
 * a scalar. No matching credit.
 * Remaining issue: declaration evidence. The sound handle at D_00206F34 is
 * read as an array element so that its load stays after the velocity
 * stores. Accepted LEVEL_01_12F278 declares it as a scalar int, and the
 * neighbouring words at D_00206F2C and D_00206F30 have other types in
 * other accepted sources.
 * Reopen with evidence for an array at D_00206F2C to D_00206F34 shared by
 * those sources, or a scalar form that keeps the load after the stores.
 */
typedef struct Mat {
    float a[4];
    float b[4];
    float c[4];
    float p[4];
} Mat;

typedef struct Snd {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Snd;

typedef struct Obj {
    char pad00[0x40];
    Mat mat;
    int w80;
    int w84;
    float pos[3];
    char pad94[4];
    float vel[3];
    char padA4[0x1C];
    int wC0;
    char padC4[2];
    char bC6;
    char padC7;
    char bC8;
    char bC9;
} Obj;

extern float D_00218280[3];
extern int D_00206F34[1];
extern void func_0809D0(Mat *m, int sound, int *handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);

static __inline__ void CopyMat(Mat *d, Mat *s)
{
    d->c[0] = s->c[0];
    d->c[1] = s->c[1];
    d->c[2] = s->c[2];
    d->c[3] = s->c[3];
    d->a[0] = s->a[0];
    d->a[1] = s->a[1];
    d->a[2] = s->a[2];
    d->a[3] = s->a[3];
    d->b[0] = s->b[0];
    d->b[1] = s->b[1];
    d->b[2] = s->b[2];
    d->b[3] = s->b[3];
    d->p[0] = s->p[0];
    d->p[1] = s->p[1];
    d->p[2] = s->p[2];
    d->p[3] = s->p[3];
}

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

static __inline__ void Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ void Scale3(float *d, float *s, float k)
{
    d[0] = s[0] * k;
    d[1] = s[1] * k;
    d[2] = s[2] * k;
}

static __inline__ void AddTo3(float *d, float *s)
{
    d[0] += s[0];
    d[1] += s[1];
    d[2] += s[2];
}

static __inline__ void StartSound(Mat *m, int *handle)
{
    if (D_00206F34[0] != 0) {
        func_0809D0(m, D_00206F34[0], handle, 0, 0, 0, 0, 1,
                    ((Snd *)D_00206F34[0])->f14, ((Snd *)D_00206F34[0])->f18,
                    ((Snd *)D_00206F34[0])->f1C, ((Snd *)D_00206F34[0])->f20);
    }
}

void func_12FE40(Obj *o, Mat *m, Mat *n, float *p)
{
    float g[3];
    float t[3];

    o->bC6 = 0;
    o->bC9 = 0;
    o->bC8 = 0;
    o->w80 = 0;
    o->w84 = 0;
    CopyMat(&o->mat, m);
    Copy3(o->pos, p);
    Neg3(o->mat.b, n->c);
    Copy3(o->mat.c, n->b);
    Copy3(o->mat.a, n->a);
    Copy3(g, D_00218280);
    Add3(t, o->mat.p, g);
    Scale3(o->vel, o->pos, 6.0f);
    AddTo3(o->vel, t);
    StartSound(m, &o->wC0);
}
