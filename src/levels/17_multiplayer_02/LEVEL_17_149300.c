/* USA LEVEL_17.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_150228.c
   (LEVEL_16.REL 0x150228), placed at 0x149300..+176. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern void func_037A88(int a0, char *a1);
extern void func_116C28(int a0);
extern void func_0A7488(int a0, char *a1, int a2);
extern char D_001C6790[];
extern char D_001C6778[];

void func_150228(char *a0, int a1)
{
    int *s2 = *(int **)(a0 + 0x58);
    int i;

    if (a1 != 0) {
        func_037A88(a1, a0);
        *s2 = a1;
        a0[0x45] = 1;
        func_116C28(a1);
    }

    for (i = 0; i < 2; i++) {
        if (s2[1] != 0) {
            do { func_0A7488(i, D_001C6778, 0x69A); } while (0);
        } else {
            func_0A7488(i, D_001C6790, 0x699);
        }
    }
}
