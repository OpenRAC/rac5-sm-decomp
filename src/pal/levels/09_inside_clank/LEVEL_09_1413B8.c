/* RAC5 role
 * Symbol: func_1413B8
 * Name: StartBlasterShot
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Spends one use and chooses the firing interval for the current variant.
 *   Routes a secondary shot to the linked object in mode six or starts the main effect
 *   in mode four with 1/25 second elapsed.
 * Evidence: func_023920 supplies the item two count. The extra object set up by
 *   func_13FED0 receives func_141650 on the secondary path.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1426C0
 */
extern int D_002043F0;
extern unsigned char D_002186B0[];
extern float D_00206698[];

extern char *func_023920(int a0, int a1);
extern int func_024198(int a0, int a1);
extern void func_141650(void *a0, int a1);
extern void func_1250E8(void *a0, void *a1, void *a2, int a3);

void func_1413B8(char *a0, char a1, char a2)
{
    char *s1;
    char *s2;
    char *p;
    int idx;

    s2 = *(char **)(a0 + 0x58);
    s1 = *(char **)s2;
    p = func_023920(2, *(int *)(s1 + 0xF8));
    *(int *)(p + 0x40) = *(int *)(p + 0x40) - 1;
    idx = 0;
    if (func_024198(2, *(int *)(s1 + 0xF8)) != 0) {
        idx = 1;
    }
    *(float *)(s2 + 4) = D_00206698[idx];
    if (a1 == 1 && *(int *)(s2 + 0xC) != 0) {
        func_141650(*(void **)(s2 + 0xC), a2);
        *(float *)(s2 + 0xB4) = 0.0f;
        a0[0x45] = 6;
    } else {
        func_1250E8(a0, s2 + 8, s2 + 0x68, a2);
        *(float *)(s2 + 0xB4) = (1.0f / 25.0f);
        s2[0xB9] = 0;
        a0[0x45] = 4;
    }
    if (D_002043F0 == 7 && (D_002186B0[0xD] >= 1 && D_002186B0[0xD] <= 0x3F)) {
        D_002186B0[0xD] = 0x80;
    } else if (D_002043F0 == 9 && (D_002186B0[0xD] >= 1 && D_002186B0[0xD] <= 0x3F)) {
        D_002186B0[0xD] = 0x80;
    }
}
