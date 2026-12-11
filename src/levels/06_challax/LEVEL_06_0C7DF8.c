/* LEVEL_06:0x0C7DF8 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00318E98[];
extern struct Item D_00203090[];

extern int func_0B4D38(int *, unsigned int);
extern unsigned int func_0258B8(int, int);
extern unsigned int func_025960(int, unsigned int);
extern int func_0B4140(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00318E98;

    for (i = 0; i < 7; ++i) {
        int entry = func_0B4D38(set, i);
        if (entry != 0) {
            struct Item *item = &D_00203090[*(int *)(entry + 0xd0)];
            if (func_0258B8(0x9b, 0xff) == item->code) {
                func_0B4140(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_025960(0x9a, item->code)) {
                func_0B4140(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0B4140(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
