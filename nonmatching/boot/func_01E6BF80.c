/*
 * Isolated SN link, gnu-ee-trial (-O2 -G0). 480 bytes for a 468-byte body.
 * 112 differing words, first at +0x4.
 * Use the existing particle callers to confirm the settings layout and
 * 3-by-4 transform grouping.
 */
/* USA boot: build the star-streak emitter and advance the fractional count. */
typedef struct { float x, y, z; } VEC3;
typedef struct { float f[12]; } EmitterBasis;
typedef struct {
    VEC3 minimum, maximum;
    EmitterBasis *basis;
    float *settings;
} StreakBoxEmitter;

extern const VEC3 D_01EF0578;
extern const VEC3 D_01EF0588;
extern float D_01EF0570;
extern float D_01EF0598[];
extern int D_01EF05C4;
extern float D_01EF061C;
extern float D_01F66C40[];
extern EmitterBasis D_01F61DF0;

extern float floorf(float);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(
    int, const StreakBoxEmitter *, int, float, float);

void func_01E6BF80(const VEC3 *origin)
{
    StreakBoxEmitter emitter;
    StreakBoxEmitter *box = &emitter;
    EmitterBasis *basis = &D_01F61DF0;
    float *matrix = D_01F66C40;
    float *fraction = &D_01EF061C;
    VEC3 position = *origin;
    float rate, reciprocal, old_count, accumulated, whole;
    int handle;

    box->minimum.x = D_01EF0578.x - D_01EF0588.x;
    box->minimum.y = D_01EF0578.y - D_01EF0588.y;
    box->minimum.z = D_01EF0578.z - D_01EF0588.z;
    box->maximum.x = D_01EF0578.x + D_01EF0588.x;
    box->maximum.y = D_01EF0578.y + D_01EF0588.y;
    box->maximum.z = D_01EF0578.z + D_01EF0588.z;

    basis->f[0] = matrix[0];
    basis->f[6] = matrix[8];
    basis->f[7] = matrix[9];
    basis->f[8] = matrix[10];
    basis->f[1] = matrix[1];
    basis->f[2] = matrix[2];
    basis->f[3] = matrix[4];
    basis->f[4] = matrix[5];
    basis->f[5] = matrix[6];
    basis->f[9] = position.x;
    basis->f[10] = position.y;
    basis->f[11] = position.z;

    box->basis = basis;
    handle = D_01EF05C4;
    box->settings = D_01EF0598;

    rate = D_01EF0570;
    if (rate != 0.0f)
        reciprocal = 1.0f / rate;
    else
        reciprocal = 0.0f;
    old_count = *fraction;
    accumulated = old_count + rate;
    whole = floorf(accumulated);
    if (whole > 0.0f) {
        EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(
            handle, box, (int)whole, (1.0f - old_count) * reciprocal, reciprocal);
        *fraction = accumulated - whole;
    } else {
        *fraction = accumulated;
    }
}
