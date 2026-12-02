/*
 * USA LEVEL_01.REL candidate [0x0E4890, 0x0E4944).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked body exact in LEVEL_01.REL (180 bytes).
 * Other placements require their local symbol bindings.
 * Resolve the per-module texture table, callback and constructor bindings
 * with the coordinator and qualify the nonzero suffix separately from the
 * proven 180-byte body.
 */
extern unsigned int D_00297DC0[];
extern char D_000E3D40[];
extern char D_000E3AE8[];
extern void func_096948(unsigned int *, unsigned int, unsigned int,
                        int, int, int, unsigned int);

void func_0E4890(unsigned int *descriptor, int variant, int texture,
                 int mode, int alternate)
{
    int clamped;
    int field;
    unsigned int idle;
    unsigned int low;
    unsigned int word;

    idle = mode == 0;
    alternate ^= 1;
    if (variant == 4) {
        field = 9;
    } else {
        clamped = 3;
        if (variant < 3)
            clamped = variant;
        if (clamped < 0)
            clamped = 0;
        field = (alternate != 0 ? 23 : 19) - clamped;
    }
    word = ((unsigned int)field << 27) | (D_00297DC0[texture] << 16) |
           (idle << 15);
    low = ((unsigned int)mode << 6) | 0x7000;
    func_096948(descriptor, (word | low) | 5, (unsigned int)D_000E3D40,
                0x48, 0, -1, (unsigned int)D_000E3AE8);
}
