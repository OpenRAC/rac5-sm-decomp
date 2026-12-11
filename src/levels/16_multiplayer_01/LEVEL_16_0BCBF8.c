/* LEVEL_16:0x0BCBF8 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_0027A198[];
extern struct Item D_001C90D0[];

extern int func_0A9488(int *, unsigned int);
extern unsigned int func_024EA8(int, int);
extern unsigned int func_024F50(int, unsigned int);
extern int func_0A8890(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_0027A198;

    for (i = 0; i < 7; ++i) {
        int entry = func_0A9488(set, i);
        if (entry != 0) {
            struct Item *item = &D_001C90D0[*(int *)(entry + 0xd0)];
            if (func_024EA8(0x9b, 0xff) == item->code) {
                func_0A8890(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_024F50(0x9a, item->code)) {
                func_0A8890(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0A8890(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
