/*
 * pinned links 312/320 bytes, 54 different words, first byte +0x8.
 * Use 085660 as a loop control and preserve the lobby's queue and helper
 * bindings.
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

extern double func_0F9510(float value);
extern int func_0F9040(double first, double second);
extern double func_0F8AB0(double first, double second);
extern unsigned int D_00106ADC;
extern struct Model *D_00171E00[];

void func_0729E8(struct Model *model)
{
    const double threshold = 0.000009999999747378752;
    unsigned int count = model->count;
    unsigned int i;
    int has_bloom = 0;

    for (i = 0; i < count; ++i) {
        struct Material *material = &model->materials[i];
        double value = func_0F9510(material->first);
        if (func_0F9040(value, 0.0) < 0)
            value = func_0F8AB0(0.0, value);
        if (func_0F9040(value, threshold) > 0) {
            has_bloom = 1;
            continue;
        }
        value = func_0F9510(material->second);
        if (func_0F9040(value, 0.0) < 0)
            value = func_0F8AB0(0.0, value);
        if (func_0F9040(value, threshold) > 0)
            has_bloom = 1;
    }

    if (has_bloom) {
        unsigned int index = D_00106ADC;
        if (index < 64) {
            D_00106ADC = index + 1;
            D_00171E00[index] = model;
        }
    }
}
