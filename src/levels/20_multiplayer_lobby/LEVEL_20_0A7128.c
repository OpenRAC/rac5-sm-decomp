/* LEVEL_20:0x0A7128 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_0019D9D8[];
extern struct Item D_0012A150[];

extern int func_0939B8(int *, unsigned int);
extern unsigned int func_021A20(int, int);
extern unsigned int func_021AC8(int, unsigned int);
extern int func_092DC0(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_0019D9D8;

    for (i = 0; i < 7; ++i) {
        int entry = func_0939B8(set, i);
        if (entry != 0) {
            struct Item *item = &D_0012A150[*(int *)(entry + 0xd0)];
            if (func_021A20(0x9b, 0xff) == item->code) {
                func_092DC0(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_021AC8(0x9a, item->code)) {
                func_092DC0(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_092DC0(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
