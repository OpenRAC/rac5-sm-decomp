/* RAC5 role
 * Symbol: func_05A568
 * Name: UpdateCameraAndListener
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Copies transforms, updates the active camera hook and forwards
 *   rendering parameters.
 * Evidence: The hook receives a fiftieth of a second and func_0AE890 receives
 *   the position. The flag meanings are uncertain.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x05A6F0
 */

typedef struct Mat {
    float a[4];
    float b[4];
    float c[4];
    float p[4];
} Mat;

typedef struct Hook {
    char pad_00[0x1C];
    void (*update)(void *cam, float dt);
} Hook;

typedef struct Cam {
    Mat m;
    Hook *hook;
} Cam;

typedef struct Glob {
    char pad_00[0x130];
    float aspect;
    char pad_134[0x38];
    Cam *cam_16C;
    Cam *cam_170;
    char pad_174[0x24];
    float f_198;
} Glob;

typedef struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x234];
    float f_270;
    char pad_274[0x328];
    Mat *mat_59C;
} Obj;

extern Glob D_002206F8;
extern void func_05C7F0(Obj *o);
extern void func_0AE890(float *p);
extern void func_0AE860(float a, float b);
extern void func_0AE880(float a);
extern void func_0AE820(int a, int b);
extern void func_0B4348(int a);
extern void func_0B4488(int a);
extern void func_0B45C8(int a);

static __inline__ void Nudge(float *p, float *d, float k)
{
    p[0] += d[0] * k;
    p[1] += d[1] * k;
    p[2] += d[2] * k;
}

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

void func_05A568(Obj *o)
{
    Cam *c;

    func_05C7F0(o);
    if (D_002206F8.cam_16C != 0) {
        CopyMat(&D_002206F8.cam_16C->m, o->mat_59C);
    }
    if (D_002206F8.cam_170 != 0) {
        CopyMat(&D_002206F8.cam_170->m, o->mat_59C);
        Nudge(D_002206F8.cam_170->m.p, D_002206F8.cam_170->m.b, -0.10000000149011612f);
    }
    c = D_002206F8.cam_16C;
    if (c != 0 && c->hook != 0 && c->hook->update != 0) {
        c->hook->update(c, (1.0f / 50.0f));
    }
    func_0AE890(o->pos);
    func_0AE860(250.0f, D_002206F8.aspect * 0.5f);
    func_0AE880(o->f_270 * 50.0f * 0.5f);
    func_0AE820(D_002206F8.f_198 > 0.0f, 0x4B);
    func_0B4348(1);
    func_0B4488(1);
    func_0B45C8(1);
}
