/* USA LEVEL_18.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_150228.c
   (LEVEL_16.REL 0x150228), placed at 0x14E9A0..+176. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern void func_036A68(int a0, char *a1);
extern void func_1162A0(int a0);
extern void func_0A6F20(int a0, char *a1, int a2);
extern char D_001D50D0[];
extern char D_001D50B8[];

void func_150228(char *a0, int a1)
{
    int *s2 = *(int **)(a0 + 0x58);
    int i;

    if (a1 != 0) {
        func_036A68(a1, a0);
        *s2 = a1;
        a0[0x45] = 1;
        func_1162A0(a1);
    }

    for (i = 0; i < 2; i++) {
        if (s2[1] != 0) {
            do { func_0A6F20(i, D_001D50B8, 0x69A); } while (0);
        } else {
            func_0A6F20(i, D_001D50D0, 0x699);
        }
    }
}
