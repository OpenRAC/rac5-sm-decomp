/* USA LEVEL_08.REL 0x03BD38, 324-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 328 bytes with
 * 53 differing words, first at +0x0. The named import site is displaced.
 * Recover the 0x80 stack frame and live optional-output pointer before evaluating shared binding. The measured divpad route adds more padding than this body uses.
 */
typedef struct {
    char pad00[0x20];
    char *entries;
    unsigned int pad24;
    int count;
} Emitter;

typedef struct {
    float value[15];
} Transform;

typedef struct {
    float value[12];
} ScaledTransform;

typedef struct {
    float words[4];
} Sample;

extern float sqrtf(float value);
extern int rand(void);
extern void func_13A208(ScaledTransform *out, void *unused, Transform *in,
                        float x, float y, float z);
extern float func_03B518(Sample *sample, Emitter *emitter, int entry,
                         float *transform, float size, float seed);
extern int func_03B678(Emitter *emitter, int i, ScaledTransform *transform,
                       Sample *sample, int mode, float size);

void func_03BD38(Emitter *emitter, Transform *in, int *output)
{
    ScaledTransform matrix;
    Sample sample;
    float *axis = &in->value[8];
    float size = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    float inv = 1.0f / size;
    int i;
    int offset;

    func_13A208(&matrix, 0, in, inv, inv, inv);
    offset = 0;
    for (i = 0; i < emitter->count; ++i) {
        float seed = (float)rand();
        int entry = (int)(emitter->entries + offset + 0xD8);
        int result;

        func_03B518(&sample, emitter, entry, matrix.value, size, seed);
        result = func_03B678(emitter, i, &matrix, &sample, 0, size);
        if (output != 0)
            output[i] = result;
        offset += 0xE4;
    }
}
