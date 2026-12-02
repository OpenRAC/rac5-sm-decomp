/*
 * USA LEVEL_01.REL candidate [0x0CD4F8, 0x0CD618).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 304 / 288 bytes.
 * First differing word at +0x0.
 * Recover the status-helper and UI item types from the save data and compare
 * branch layout after reconciling the declarations.
 */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_0032C118[];
extern const struct Item D_00214210[];

extern int func_0BA438(int *, unsigned int);
extern unsigned int func_027408(int, int);
extern unsigned int func_0274B0(int, unsigned int);
extern int func_0B9840(int *, unsigned int, int, int, int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;

    for (i = 0; i != 7; ++i) {
        int entry = func_0BA438(D_0032C118, i);
        if (entry != 0) {
            const struct Item *item = &D_00214210[*(int *)(entry + 0xd0)];
            if (func_027408(0x9b, 0xff) == item->code) {
                func_0B9840(D_0032C118, i, (int)0xff0080ffU,
                            (int)0xff0080ffU, (int)0xff808080U, 0);
                continue;
            }
            if (func_0274B0(0x9a, item->code)) {
                func_0B9840(D_0032C118, i, -1, -1, (int)0xff808080U, 0);
                continue;
            }
        }
        func_0B9840(D_0032C118, i, (int)0xff808080U, (int)0xff808080U,
                    (int)0xff808080U, 0);
    }
}
