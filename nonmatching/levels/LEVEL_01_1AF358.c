/*
 * USA Level 01: 308 of 364 expected bytes with the default GCC profile.
 * The first differing word is at +0x08. Retry when the observed endpoint
 * delta stores can be attributed to a source-level operation in this
 * spiral builder or a sibling.
 */

typedef struct {
    unsigned char pad_00[0x14];
    const float *start;
    const float *end;
    float length;
    float angle;
    float scale;
    unsigned int color;
    void *configuration;
    unsigned char pad_30[4];
    int dense;
} SpiralGroup;

extern int D_00208D34;
extern void func_1E9CB0(void *group, void *resource_key);
extern void func_1E9CD0(SpiralGroup *group, float *fraction, int join_previous);

void func_1AF358(void *slot, void *start, void *end, unsigned int color,
                 void *configuration, float scale, int dense)
{
    SpiralGroup *group = slot;
    int count = dense ? 64 : 32;
    int i;

    func_1E9CB0(group, (void *)D_00208D34);
    group->color = color;
    group->angle = 3.1415927f;
    group->scale = scale;
    group->configuration = configuration;
    group->start = start;
    group->end = end;
    group->length = 0.0f;
    group->dense = dense;

    for (i = 0; i < count; i++) {
        float fraction = (float)i / (dense ? (float)count - 1.0f : (float)count);
        func_1E9CD0(group, &fraction, 0);
    }
}
