/* LEVEL_07:0x0CF558 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00341A18[];
extern struct Item D_00228F10[];

extern int func_0BC498(int *, unsigned int);
extern unsigned int func_027768(int, int);
extern unsigned int func_027810(int, unsigned int);
extern int func_0BB8A0(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00341A18;

    for (i = 0; i < 7; ++i) {
        int entry = func_0BC498(set, i);
        if (entry != 0) {
            struct Item *item = &D_00228F10[*(int *)(entry + 0xd0)];
            if (func_027768(0x9b, 0xff) == item->code) {
                func_0BB8A0(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_027810(0x9a, item->code)) {
                func_0BB8A0(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0BB8A0(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
