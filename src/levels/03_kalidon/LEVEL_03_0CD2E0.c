/* LEVEL_03:0x0CD2E0 -- copy of the LEVEL_01_0CD4F8.c source, with this module's local names: colour the seven entries of the item set: the selected item, the usable ones and the rest. */
struct Item {
    unsigned char prefix[0xC];
    unsigned char code;
    unsigned char rest[3];
};

extern int D_00346F98[];
extern struct Item D_0022D110[];

extern int func_0BA220(int *, unsigned int);
extern unsigned int func_0272E8(int, int);
extern unsigned int func_027390(int, unsigned int);
extern int func_0B9628(int *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void func_0CD4F8(void)
{
    unsigned int i;
    int *set = D_00346F98;

    for (i = 0; i < 7; ++i) {
        int entry = func_0BA220(set, i);
        if (entry != 0) {
            struct Item *item = &D_0022D110[*(int *)(entry + 0xd0)];
            if (func_0272E8(0x9b, 0xff) == item->code) {
                func_0B9628(set, i, 0xff0080ffU, 0xff0080ffU, 0xff808080U, 0);
            } else if (func_027390(0x9a, item->code)) {
                func_0B9628(set, i, 0xffffffffU, 0xffffffffU, 0xff808080U, 0);
            } else {
                func_0B9628(set, i, 0xff808080U, 0xff808080U, 0xff808080U, 0);
            }
        }
    }
}
