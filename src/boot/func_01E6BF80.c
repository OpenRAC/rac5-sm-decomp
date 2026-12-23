/* RAC5 role
 * Symbol: func_01E6BF80
 * Name: EmitStarStreaks
 * Kind: descriptive
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Emits the star streaks of one frame. It sets a box from a fixed
 *   center and extent, places it with the axes of a stored matrix at the given
 *   origin, and emits as many whole particles as the rate gives, spread evenly
 *   over the frame. The fraction that is left is kept for the next frame.
 * Evidence: EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff receives the
 *   box, the count and the time step. The code is the same as in the speck
 *   update of the fall transition. Which matrix D_01F66C40 holds is not
 *   established here.
 * Scope: SCUS_976.15, BOOT 0x01E6BF80, one placement
 */

/* USA boot 0x01E6BF80, 468 bytes. */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float m[16];
} MATRIX4;

typedef struct {
    float f[12];
} MATRIX43;

typedef struct GCSPAR_StreckBoxParameters GCSPAR_StreckBoxParameters;

typedef struct {
    VEC3 lo;
    VEC3 hi;
    MATRIX43 *matrix;
    GCSPAR_StreckBoxParameters *parameters;
} GCSPAR_StreckBoxEmitter;

extern float D_01EF0570;
extern VEC3 D_01EF0578;
extern VEC3 D_01EF0588;
extern GCSPAR_StreckBoxParameters D_01EF0598;
extern int D_01EF05C4;
extern float D_01EF061C;
extern MATRIX43 D_01F61DF0;
extern MATRIX4 D_01F66C40;

extern float floorf(float);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int system, const GCSPAR_StreckBoxEmitter *emitter, int count, float first, float step);

static inline void BuildMatrix(MATRIX43 *out, const MATRIX4 *in, const VEC3 *position)
{
    out->f[0] = in->m[0];
    out->f[6] = in->m[8];
    out->f[7] = in->m[9];
    out->f[8] = in->m[10];
    out->f[1] = in->m[1];
    out->f[2] = in->m[2];
    out->f[3] = in->m[4];
    out->f[4] = in->m[5];
    out->f[5] = in->m[6];
    out->f[9] = position->x;
    out->f[10] = position->y;
    out->f[11] = position->z;
}

static inline void EmitAtRate(int system, const GCSPAR_StreckBoxEmitter *emitter, float rate, float *remainder)
{
    float step;
    float start;
    float total;
    float whole;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    start = *remainder;
    total = start + rate;
    whole = floorf(total);
    if (whole > 0.0f) {
        EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(system, emitter, (int)whole, (1.0f - start) * step, step);
        *remainder = total - whole;
    } else {
        *remainder = total;
    }
}

void func_01E6BF80(const VEC3 *origin)
{
    VEC3 position = *origin;
    float *remainder = &D_01EF061C;
    GCSPAR_StreckBoxEmitter emitter;

    emitter.lo.x = D_01EF0578.x - D_01EF0588.x;
    emitter.lo.y = D_01EF0578.y - D_01EF0588.y;
    emitter.lo.z = D_01EF0578.z - D_01EF0588.z;
    emitter.hi.x = D_01EF0578.x + D_01EF0588.x;
    emitter.hi.y = D_01EF0578.y + D_01EF0588.y;
    emitter.hi.z = D_01EF0578.z + D_01EF0588.z;
    BuildMatrix(&D_01F61DF0, &D_01F66C40, &position);
    emitter.matrix = &D_01F61DF0;
    emitter.parameters = &D_01EF0598;
    EmitAtRate(D_01EF05C4, &emitter, D_01EF0570, remainder);
}
