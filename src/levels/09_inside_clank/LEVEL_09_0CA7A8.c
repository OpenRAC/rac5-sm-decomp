/* LEVEL_09:0x0CA7A8 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00313898[];
extern struct Item D_001FDE10[];

extern int func_0B76E8(int *, unsigned int);
extern unsigned int func_026410(int, int);
extern unsigned int func_0264B8(int, unsigned int);
extern int func_0B6AF0(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00313898;

    for (i = 0; i < 7; ++i) {
        int entry = func_0B76E8(set, i);
        if (entry != 0) {
            struct Item *item = &D_001FDE10[*(int *)(entry + 0xd0)];
            if (func_026410(0x9b, 0xff) == item->code) {
                func_0B6AF0(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_0264B8(0x9a, item->code)) {
                func_0B6AF0(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0B6AF0(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
