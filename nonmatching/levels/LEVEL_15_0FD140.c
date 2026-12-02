/* Advance the paired ring accumulators and write the interpolated basis.
 *
 * The qualified divide-padding route emits 492 bytes for both 512-byte USA
 * bodies. The first difference is +0x00. Reopen by tracking the three
 * independent basis-row pointers carried across the normalization call.
 */
typedef struct {
    float real;
    float imaginary;
    float cosine;
    float sine;
} RingTerm;

typedef struct {
    unsigned char reserved_00[0x40];
    float kick;
    float sine;
    float cosine;
    float translation_weight;
} RingPreset;

typedef struct {
    const RingPreset *preset;
    RingTerm terms[4];
    float x;
    float y;
} RingEntry;

typedef struct {
    float basis[3][3];
    float translation[3];
} RingTransform;

extern float sqrtf(float);

void func_0FD140(RingTransform *out, RingEntry *entry, float weight)
{
    const RingPreset *preset = entry->preset;
    RingTerm *term;
    float angular;
    float rise;
    float inverse;
    float sine;
    float correction;

    for (term = entry->terms; term != entry->terms + 4; ++term) {
        float real = term->real;
        float imaginary = term->imaginary;
        float cosine = term->cosine;
        float sine = term->sine;

        term->imaginary = cosine * imaginary + sine * real;
        term->real = cosine * real - sine * imaginary;
    }

    angular = entry->terms[0].imaginary;
    for (term = entry->terms + 1; term != entry->terms + 2; ++term)
        angular += term->imaginary;
    rise = entry->terms[2].imaginary;
    angular *= weight;
    for (term = entry->terms + 3; term != entry->terms + 4; ++term)
        rise += term->imaginary;

    inverse = 1.0f / sqrtf(angular * angular + 1.0f);
    sine = angular * inverse;
    correction = inverse - 1.0f;
    out->basis[1][0] = sine;
    out->basis[1][2] = 0.0f;
    out->basis[1][1] = inverse;
    out->basis[0][0] = inverse;
    out->basis[0][2] = 0.0f;
    out->basis[2][0] = 0.0f;
    out->basis[0][1] = -out->basis[1][0];
    out->basis[2][2] = 1.0f;
    out->basis[2][1] = 0.0f;

    entry->y += preset->kick * sine;
    {
        float y = entry->y + entry->x * preset->sine;
        float ycos = y * preset->cosine;
        float x = ycos + entry->x * preset->cosine;

        entry->x = x;
        entry->y = ycos - x * preset->sine;
        out->translation[0] = weight * x;
    }
    out->translation[2] = 0.0f;
    out->translation[1] = weight * (rise + correction * preset->translation_weight);
}
