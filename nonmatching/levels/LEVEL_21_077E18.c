/* Registers a material if either member of a float pair exceeds the update threshold.
 * USA LEVEL_21.REL entry 0x077E18.
 * Pinned GNU EE with Ps2EeAs reproduces all 320 bytes in a diagnostic
 * link using the module-local fptodp, dpcmp and dpsub addresses.
 * The strict resolver lacks reviewed bindings for these generated calls.
 * Reopen with per-module bindings for all three soft-float helpers.
 */
typedef struct {
    float a;
    float b;
    char pad[0x34];
} MatEntry;

typedef struct {
    char pad0[0x6c];
    unsigned int count;
    char pad1[0x2c];
    MatEntry entries[1];
} Material;

extern unsigned int D_0014B04C;
extern Material *D_001B0180[64];

void func_077E18(Material *material)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < material->count; i++) {
        double value = material->entries[i].a;
        if (value < 0)
            value = -value;
        if (!(value > 1e-5f)) {
            value = material->entries[i].b;
            if (value < 0)
                value = -value;
            if (!(value > 1e-5f))
                continue;
        }
        found = 1;
    }
    if (found && D_0014B04C < 64)
        D_001B0180[D_0014B04C++] = material;
}
