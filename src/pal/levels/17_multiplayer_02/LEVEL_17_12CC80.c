/* RAC5 role
 * Symbol: func_12CC80
 * Name: StartBlasterShot
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Spends one use and chooses the firing interval for the current variant.
 *   Routes a secondary shot to the linked object in mode six or starts the main effect
 *   in mode four with 1/25 second elapsed.
 * Evidence: func_021A48 supplies the item two count. The extra object set up by
 *   func_12B658 receives func_12CF18 on the secondary path.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x12DF00
 */
extern int D_001C3920;
extern unsigned char D_001D0F30[];
extern float D_001C4678[];

extern char *func_021A48(int a0, int a1);
extern int func_0221E8(int a0, int a1);
extern void func_12CF18(void *a0, int a1);
extern void func_108508(void *a0, void *a1, void *a2, int a3);

void func_12CC80(char *a0, char a1, char a2)
{
    char *s1;
    char *s2;
    char *p;
    int idx;

    s2 = *(char **)(a0 + 0x58);
    s1 = *(char **)s2;
    p = func_021A48(2, *(int *)(s1 + 0xF8));
    *(int *)(p + 0x40) = *(int *)(p + 0x40) - 1;
    idx = 0;
    if (func_0221E8(2, *(int *)(s1 + 0xF8)) != 0) {
        idx = 1;
    }
    *(float *)(s2 + 4) = D_001C4678[idx];
    if (a1 == 1 && *(int *)(s2 + 0xC) != 0) {
        func_12CF18(*(void **)(s2 + 0xC), a2);
        *(float *)(s2 + 0xB4) = 0.0f;
        a0[0x45] = 6;
    } else {
        func_108508(a0, s2 + 8, s2 + 0x68, a2);
        *(float *)(s2 + 0xB4) = (1.0f / 25.0f);
        s2[0xB9] = 0;
        a0[0x45] = 4;
    }
    if (D_001C3920 == 7 && (D_001D0F30[0xD] >= 1 && D_001D0F30[0xD] <= 0x3F)) {
        D_001D0F30[0xD] = 0x80;
    } else if (D_001C3920 == 9 && (D_001D0F30[0xD] >= 1 && D_001D0F30[0xD] <= 0x3F)) {
        D_001D0F30[0xD] = 0x80;
    }
}
