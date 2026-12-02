/* LEVEL_10.REL:0x0942C8.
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

extern double func_1F4398(float);
extern int func_1F3EC8(double, double);
extern double func_1F3938(double, double);
extern unsigned int D_001FF3CC;
extern void *D_002A1540[];

void func_0942C8(struct Material *material)
{
    unsigned int index;
    unsigned int count = material->layer_count;
    unsigned int has_bloom = 0;
    struct BloomLayer *layer = material->layers;

    for (index = 0; index < count; index++, layer++) {
        double first = func_1F4398(layer->first);
        if (func_1F3EC8(first, 0.0) < 0)
            first = func_1F3938(0.0, first);
        if (func_1F3EC8(first, (double)0.00001f) > 0) {
            has_bloom = 1;
        } else {
            double second = func_1F4398(layer->second);
            if (func_1F3EC8(second, 0.0) < 0)
                second = func_1F3938(0.0, second);
            if (func_1F3EC8(second, (double)0.00001f) > 0)
                has_bloom = 1;
        }
    }
    if (has_bloom && D_001FF3CC < 64)
        D_002A1540[D_001FF3CC++] = material;
}
