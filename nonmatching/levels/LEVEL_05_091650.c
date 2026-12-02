/* LEVEL_05.REL 0x091650, 320-byte body.
 * Scans 60-byte material entries and appends the material when either component exceeds the threshold in magnitude.
 * The pinned route links 296 of 320 bytes, with 78 differing words from +0x4.
 * Recover the source or measured route for the two inline double immediates and the original loop-entry schedule.
 */
struct BloomEntry {
    float threshold_x;
    float threshold_y;
    char pad08[0x34];
};

struct BloomMaterial {
    char pad00[0x6c];
    unsigned int count;
    char pad70[0x2c];
    struct BloomEntry entries[0];
};

extern double func_1DA738(float);
extern int func_1DA268(double, double);
extern double func_1D9CD8(double, double);
extern unsigned int D_001E574C;
extern struct BloomMaterial *D_00284000[64];

static __inline__ int is_nonzero(float component)
{
    double value = func_1DA738(component);
    if (func_1DA268(value, 0.0) < 0)
        value = func_1D9CD8(0.0, value);
    return func_1DA268(value, (double)1.0e-5f) > 0;
}

void func_091650(struct BloomMaterial *material)
{
    unsigned int count = material->count;
    const struct BloomEntry *entry = material->entries;
    unsigned int i;
    int active = 0;

    for (i = 0; i < count; i++, entry++) {
        if (is_nonzero(entry->threshold_x) || is_nonzero(entry->threshold_y))
            active = 1;
    }
    if (active && D_001E574C < 64) {
        unsigned int slot = D_001E574C;
        D_001E574C = slot + 1;
        D_00284000[slot] = material;
    }
}
