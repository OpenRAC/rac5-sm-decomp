/* USA VehicleHuskSmasher update at LEVEL_04:1D7D48 and LEVEL_08:1FCCC8.
 * Pinned GNU EE, -O2 -G0, gnu-ee-trial assembler. The 240-byte LEVEL_04
 * link differs in two words from +0xB4. The step reload precedes the
 * store of the zero clamp operand. Retail executes the store first.
 * LEVEL_08 needs the same registration helper and hook table roles at
 * their local addresses. Retry with evidence for the clamp operand
 * lifetime that keeps the zero store between the Z store and the reload.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    void *f_00;
    void *f_04;
} Rec;

typedef struct {
    Rec f_00[8];
    void *f_40;
    unsigned char f_44;
    unsigned char f_45;
    unsigned char f_46;
} Tab;

typedef struct {
    char pad_00[0x58];
    Tab *f_58;
} Outer;

typedef struct {
    char pad_00[0x64];
    int f_64;
} Target;

typedef void (*Hook)(Target *, int);

typedef struct {
    Outer *owner;
    float step;
    float dx;
    float dz;
} Mover;

typedef struct {
    char pad0[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    Mover *mover;
} Obj;

extern Hook D_00243A88[];

extern void func_1D4D88(Outer *owner, Target *target, Hook *hooks, int mode);
extern float fabsf(float x);

static __inline__ int Near(float a)
{
    return fabsf(a) <= 9.999999747378752e-06f;
}

static __inline__ float *MaxPtr(float *z, float *v)
{
    if (*v < *z)
        return z;
    return v;
}

void func_1D7D48(Obj *o)
{
    Mover *m;
    float val;
    float s;
    float zero;
    Vec3 *pp;

    m = o->mover;
    if (o->state == 1) {
        func_1D4D88(m->owner, (Target *)o, D_00243A88, 0);
        o->state = 0;
    }
    s = m->step;
    if ((Near(s) & 0xFF) != 0) {
        return;
    }
    pp = &o->pos;
    o->pos.x = o->pos.x + m->dx * s;
    pp->z = pp->z + m->dz * s;
    val = m->step - 0.005555556155741215f;
    zero = 0.0f;
    m->step = *MaxPtr(&zero, &val);
}
