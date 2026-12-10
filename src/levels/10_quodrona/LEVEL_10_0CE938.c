/* LEVEL_10:0x0CE938 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00335518[];
extern struct Item D_0021D190[];

extern int func_0BB780(int *, unsigned int);
extern unsigned int func_026CE8(int, int);
extern unsigned int func_026D90(int, unsigned int);
extern int func_0BAB88(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00335518;

    for (i = 0; i < 7; ++i) {
        int entry = func_0BB780(set, i);
        if (entry != 0) {
            struct Item *item = &D_0021D190[*(int *)(entry + 0xd0)];
            if (func_026CE8(0x9b, 0xff) == item->code) {
                func_0BAB88(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_026D90(0x9a, item->code)) {
                func_0BAB88(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0BAB88(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
