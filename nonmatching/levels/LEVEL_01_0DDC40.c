/* USA LEVEL_01.REL:0x0DDC40. Measured with gnu-ee-trial-divpad.
 * Linked 456 of 468 bytes with 109 differing words.
 * First difference at +0x1C.
 * Reopen after explaining the signed remainder sequence and the initial loop stores.
 */
struct SequenceParticle {
    char pad_00[8];
    float sin_angle;
    float cos_angle;
    char pad_10[0x18];
    float field_28;
    float field_2c;
    float field_30;
    char pad_34[0x0c];
};

struct SequenceParameters {
    char pad_00[0x14];
    float field_14;
    float alpha;
};

struct ParticleSequence {
    unsigned int unknown_00;
    struct ParticleSequence *next;
    struct SequenceParticle *particles;
    unsigned short start, count;
    unsigned int unknown_10;
    int mode;
    unsigned int field_18;
    unsigned int color;
    float field_20;
    float field_24;
    float field_28;
    unsigned int field_2c;
    const struct SequenceParameters *parameters;
};

extern unsigned int func_1EB278(float value);
extern int rand(void);
extern float cosf(float value);
extern float sqrtf(float value);

void func_0DDC40(struct ParticleSequence *sequence, unsigned int color, float value)
{
    struct ParticleSequence *node;

    sequence->field_24 = value;
    node = sequence->next;
    sequence->color = (func_1EB278(sequence->parameters->alpha) << 24) | color;
    sequence->mode = 2;
    sequence->field_2c = sequence->field_18;
    sequence->field_20 = sequence->parameters->field_14;

    for (; node != sequence; node = node->next) {
        struct SequenceParticle *particle = node->particles + node->start;
        struct SequenceParticle *end = particle + node->count;

        do {
            float angle = (float)rand() * 4.656613e-10f * 0.09f + 0.01f;
            float cosine, sine;

            angle *= (float)(rand() % 2) * 2.0f - 1.0f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            particle->sin_angle = sine;
            particle->cos_angle = cosine;
            particle->field_30 = 0.0f;
            particle->field_28 = 0.0f;
            particle->field_2c = sequence->field_28;
        } while (++particle != end);
    }
}
