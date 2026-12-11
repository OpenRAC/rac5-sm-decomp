/* LEVEL_05:0x0CBAA0 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00317FD8[];
extern struct Item D_00203110[];

extern int func_0B89E0(int *, unsigned int);
extern unsigned int func_026148(int, int);
extern unsigned int func_0261F0(int, unsigned int);
extern int func_0B7DE8(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00317FD8;

    for (i = 0; i < 7; ++i) {
        int entry = func_0B89E0(set, i);
        if (entry != 0) {
            struct Item *item = &D_00203110[*(int *)(entry + 0xd0)];
            if (func_026148(0x9b, 0xff) == item->code) {
                func_0B7DE8(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_0261F0(0x9a, item->code)) {
                func_0B7DE8(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0B7DE8(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
