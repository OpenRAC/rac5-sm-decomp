/* LEVEL_15.REL:0x077E18.
 * The pinned route links 312 of 320 bytes, with 58 differing words.
 * First differing word at +0x4.
 * Reopen after explaining the original register materialization of the promoted float threshold and the loop schedule.
 */
struct BloomLayer {
    float first;
    float second;
    char pad08[0x34];
};

struct Material {
    char pad00[0x6c];
    unsigned int layer_count;
    char pad70[0x2c];
    struct BloomLayer layers[1];
};

extern double func_140038(float);
extern int func_13FB68(double, double);
extern double func_13F5D8(double, double);
extern unsigned int D_0014B04C;
extern void *D_001B0180[];

void func_077E18(struct Material *material)
{
    unsigned int index;
    unsigned int count = material->layer_count;
    unsigned int has_bloom = 0;
    struct BloomLayer *layer = material->layers;

    for (index = 0; index < count; index++, layer++) {
        double first = func_140038(layer->first);
        if (func_13FB68(first, 0.0) < 0)
            first = func_13F5D8(0.0, first);
        if (func_13FB68(first, (double)0.00001f) > 0) {
            has_bloom = 1;
        } else {
            double second = func_140038(layer->second);
            if (func_13FB68(second, 0.0) < 0)
                second = func_13F5D8(0.0, second);
            if (func_13FB68(second, (double)0.00001f) > 0)
                has_bloom = 1;
        }
    }
    if (has_bloom && D_0014B04C < 64)
        D_001B0180[D_0014B04C++] = material;
}
