/* LEVEL_01:0x0CD4F8 -- colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_0032C118[];
extern struct Item D_00214210[];

extern int func_0BA438(int *, unsigned int);
extern unsigned int func_027408(int, int);
extern unsigned int func_0274B0(int, unsigned int);
extern int func_0B9840(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_0032C118;

    for (i = 0; i < 7; ++i) {
        int entry = func_0BA438(set, i);
        if (entry != 0) {
            struct Item *item = &D_00214210[*(int *)(entry + 0xd0)];
            if (func_027408(0x9b, 0xff) == item->code) {
                func_0B9840(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_0274B0(0x9a, item->code)) {
                func_0B9840(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0B9840(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
