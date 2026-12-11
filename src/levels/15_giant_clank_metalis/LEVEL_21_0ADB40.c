/* LEVEL_21:0x0ADB40 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00243958[];
extern struct Item D_00168990[];

extern int func_09AA80(int *, unsigned int);
extern unsigned int func_0213F8(int, int);
extern unsigned int func_0214A0(int, unsigned int);
extern int func_099E88(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00243958;

    for (i = 0; i < 7; ++i) {
        int entry = func_09AA80(set, i);
        if (entry != 0) {
            struct Item *item = &D_00168990[*(int *)(entry + 0xd0)];
            if (func_0213F8(0x9b, 0xff) == item->code) {
                func_099E88(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_0214A0(0x9a, item->code)) {
                func_099E88(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_099E88(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
