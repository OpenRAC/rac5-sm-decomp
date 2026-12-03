/* USA boot. Emit dream-transition specks from the dream camera transform
 * and carry the remaining fractional particle count into the next frame.
 * The emitter parameter record has mixed fields and stays opaque here. */
typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[16]; } MATRIX4;
typedef struct { float f[12]; } DST;
typedef struct GCSPAR_StreckBoxParameters GCSPAR_StreckBoxParameters;
typedef struct {
    VEC3 lo;
    VEC3 hi;
    DST *dst;
    GCSPAR_StreckBoxParameters *aux;
} GCSPAR_StreckBoxEmitter;
extern float D_01EF07FC;
extern float D_01EF0800[];
extern float D_01EF0810[];
/* The emitter reads float fields and a packed color word from this object. */
extern GCSPAR_StreckBoxParameters D_01EF0820;
extern int D_01EF084C;
extern float D_01EF0864;
extern DST D_01F67D20;
/* The camera update writes this same 4x4 matrix. */
extern MATRIX4 D_01F67D60;
extern float floorf(float);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int, const GCSPAR_StreckBoxEmitter *, int, float, float);

void MCPTRANS_DREAM_SpeckEmitterUpdate__Fv(void) {
    GCSPAR_StreckBoxEmitter e;
    int h;
    GCSPAR_StreckBoxEmitter *pe = &e;
    float *pacc = &D_01EF0864;
    float inv, acc, total, n, rate;
    float *s = D_01F67D60.m;
    DST *d = &D_01F67D20;
    pe->lo.x = D_01EF0800[0] - D_01EF0810[0];
    pe->lo.y = D_01EF0800[1] - D_01EF0810[1];
    pe->lo.z = D_01EF0800[2] - D_01EF0810[2];
    pe->hi.x = D_01EF0800[0] + D_01EF0810[0];
    pe->hi.y = D_01EF0800[1] + D_01EF0810[1];
    pe->hi.z = D_01EF0800[2] + D_01EF0810[2];
    d->f[0] = s[0];
    d->f[6] = s[8];
    d->f[7] = s[9];
    d->f[8] = s[10];
    d->f[1] = s[1];
    d->f[2] = s[2];
    d->f[3] = s[4];
    d->f[4] = s[5];
    d->f[5] = s[6];
    d->f[9] = s[12];
    d->f[10] = s[13];
    d->f[11] = s[14];
    pe->dst = d;
    h = D_01EF084C;
    pe->aux = &D_01EF0820;
    rate = D_01EF07FC;
    if (rate != 0.0f) inv = 1.0f / rate; else inv = 0.0f;
    acc = *pacc;
    total = acc + rate;
    n = floorf(total);
    if (n > 0.0f) {
        EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(h, pe, (int)n, (1.0f - acc) * inv, inv);
        *pacc = total - n;
    } else *pacc = total;
}
