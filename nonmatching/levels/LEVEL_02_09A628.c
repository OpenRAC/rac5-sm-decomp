/*
 * USA LEVEL_02.REL 0x09A628. pinned GCC, GNU EE assembler, SN linker, -quiet -O2
 * -G0.
 * 312 of 320 bytes, 48 differing words, first changed byte +0x14.
 * Level placement of retained boot MATERIAL_RegisterForUpdate. Scans 0x3C-byte
 * records, checks both float fields with short-circuiting and continues after a
 * match. Soft-double operations use local fptodp at 1FFFD8, dpsub at 1FFB08 and
 * dpcmp at 1FF578.
 * Resolve compiler-emitted soft-double symbols to the original placement-local
 * routines, then retest floating immediate materialization and loop lifetimes.
 */

typedef struct {
    float a;
    float b;
    char pad08[0x34];
} MaterialEntry;

typedef struct {
    char pad00[0x6c];
    unsigned int count;
    char pad70[0x2c];
    MaterialEntry entries[0];
} Material;

extern unsigned int D_0020B38C;
extern Material *D_002AF640[64];

extern double func_1FFFD8(float);
extern int func_1FFB08(double, double);
extern double func_1FF578(double, double);

void func_09A628(Material *material)
{
    unsigned int i, found = 0;
    double value;

    for (i = 0; i < material->count; i++) {
        value = func_1FFFD8(material->entries[i].a);
        if (func_1FFB08(value, 0.0) < 0)
            value = func_1FF578(0.0, value);
        if (func_1FFB08(value, (double)1e-5f) > 0) {
            found = 1;
        } else {
            value = func_1FFFD8(material->entries[i].b);
            if (func_1FFB08(value, 0.0) < 0)
                value = func_1FF578(0.0, value);
            if (func_1FFB08(value, (double)1e-5f) > 0)
                found = 1;
        }
    }
    if (found && D_0020B38C < 64)
        D_002AF640[D_0020B38C++] = material;
}
