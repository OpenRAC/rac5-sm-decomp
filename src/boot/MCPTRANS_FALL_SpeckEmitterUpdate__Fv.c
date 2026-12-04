/* USA boot. Emit fall-transition specks from the fall camera transform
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
extern float D_01EF0750;
extern float D_01EF0758[];
extern float D_01EF0768[];
extern GCSPAR_StreckBoxParameters D_01EF0778;
extern int D_01EF07A4;
extern float D_01EF07B8;
extern DST D_01F67C88;
extern MATRIX4 D_01F67CC8;
extern float floorf(float);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int, const GCSPAR_StreckBoxEmitter *, int, float, float);

void MCPTRANS_FALL_SpeckEmitterUpdate__Fv(void) {
    GCSPAR_StreckBoxEmitter e;
    int h;
    GCSPAR_StreckBoxEmitter *pe = &e;
    float *pacc = &D_01EF07B8;
    float inv, acc, total, n, rate;
    float *s = D_01F67CC8.m;
    DST *d = &D_01F67C88;
    pe->lo.x = D_01EF0758[0] - D_01EF0768[0];
    pe->lo.y = D_01EF0758[1] - D_01EF0768[1];
    pe->lo.z = D_01EF0758[2] - D_01EF0768[2];
    pe->hi.x = D_01EF0758[0] + D_01EF0768[0];
    pe->hi.y = D_01EF0758[1] + D_01EF0768[1];
    pe->hi.z = D_01EF0758[2] + D_01EF0768[2];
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
    h = D_01EF07A4;
    pe->aux = &D_01EF0778;
    rate = D_01EF0750;
    if (rate != 0.0f) inv = 1.0f / rate; else inv = 0.0f;
    acc = *pacc;
    total = acc + rate;
    n = floorf(total);
    if (n > 0.0f) {
        EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(h, pe, (int)n, (1.0f - acc) * inv, inv);
        *pacc = total - n;
    } else *pacc = total;
}
