/*
 * pinned links 312/320 bytes, 54 different words, first byte +0x8.
 * Recover compare-result lifetime and pointer loop scheduling. Confirm the
 * local queue/count roles with the adjacent drain.
 */
/* Test both material terms against the retail bloom threshold. */
struct Material {
    char pad00[0x2c];
    float first;
    float second;
    char pad34[8];
};

struct Model {
    char pad00[0x6c];
    unsigned int count;
    struct Material materials[0];
};

extern double func_197FA8(float value);
extern int func_197AD8(double first, double second);
extern double func_197548(double first, double second);
extern unsigned int D_001A557C;
extern struct Model *D_0024E740[];

void func_085660(struct Model *model)
{
    const double threshold = 0.000009999999747378752;
    unsigned int count = model->count;
    unsigned int i;
    int has_bloom = 0;

    for (i = 0; i < count; ++i) {
        struct Material *material = &model->materials[i];
        double value = func_197FA8(material->first);
        if (func_197AD8(value, 0.0) < 0)
            value = func_197548(0.0, value);
        if (func_197AD8(value, threshold) > 0) {
            has_bloom = 1;
            continue;
        }
        value = func_197FA8(material->second);
        if (func_197AD8(value, 0.0) < 0)
            value = func_197548(0.0, value);
        if (func_197AD8(value, threshold) > 0)
            has_bloom = 1;
    }

    if (has_bloom) {
        unsigned int index = D_001A557C;
        if (index < 64) {
            D_001A557C = index + 1;
            D_0024E740[index] = model;
        }
    }
}
