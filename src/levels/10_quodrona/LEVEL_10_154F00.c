/* LEVEL_10:0x154F00 -- placement copy of LEVEL_01_156E20.c: finds the table entry tagged 0xD70D1864 (inline search helper) and runs a helper on it. */

typedef struct Entry10_156E20 {
    unsigned char pad_00[0x24];
    unsigned int key_24;
    unsigned char pad_28[0x44 - 0x28];
} Entry10_156E20;

typedef struct Obj10_156E20 {
    unsigned char pad_00[0x34];
    Entry10_156E20 *entries_34;
    unsigned int count_38;
} Obj10_156E20;

extern Obj10_156E20 *D_0020F9F0;
extern void *func_07CB88(void *class_entry, unsigned int variant,
                         const void *transform, int alpha);

static inline Entry10_156E20 *find_entry(Obj10_156E20 *o, unsigned int key) {
    Entry10_156E20 *cur;
    unsigned int i;

    for (i = 0; i < o->count_38; i++) {
        cur = &o->entries_34[i];
        if (cur->key_24 == key) {
            return cur;
        }
    }
    return 0;
}

void func_154F00(void) {
    Entry10_156E20 *found;

    found = find_entry(D_0020F9F0, 0xD70D1864);
    if (found != 0) {
        func_07CB88(found, 0, 0, 0xFF);
    }
}
