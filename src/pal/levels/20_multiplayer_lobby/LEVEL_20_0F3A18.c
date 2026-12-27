/* RAC5 role
 * Symbol: func_0F3A18
 * Name: FormatMatchSettings
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Builds the match settings labels and copies the selections into shared state.
 *   Negative choices use 0x19C1 and zero numeric limits use 0x190E.
 * Evidence: func_0F3C90 supplies D_0011E730. Three lookup tables supply option names and
 *   the mode selects 0x1A4F or 0x1A50.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F4BF8
 */
typedef struct Item {
    int f0, f4, f8, fC, f10, f14, f18, f1C;
    char t20[0x14];
    int *tab34;
    char t38[0x14];
    int *tab4C;
    char t50[0x14];
    int *tab64;
    char t68[0xA];
    char t72[0xA];
    char t7C[0xA];
    char t86[0xA];
} Item;

extern char *D_00137A28;
extern char D_001312A8[];
extern char D_001312B0[];
extern char *func_0E2118(int id);
extern char *func_0813D8(char *dst, const char *src, unsigned int n);
extern int sprintf(char *, const char *, ...);

void func_0F3A18(Item *it, void *unused1, void *unused2)
{
    if (it->f4 < 0) {
        func_0813D8(it->t38, func_0E2118(0x19C1), 0x14);
    } else {
        func_0813D8(it->t38, func_0E2118(it->tab34[it->f4]), 0x14);
    }
    if (it->f8 < 0) {
        func_0813D8(it->t50, func_0E2118(0x19C1), 0x14);
    } else {
        func_0813D8(it->t50, func_0E2118(it->tab4C[it->f8]), 0x14);
    }
    func_0813D8(it->t68, func_0E2118(it->tab64[it->fC]), 0xA);
    if (it->f10 == 0) {
        func_0813D8(it->t72, func_0E2118(0x190E), 0xA);
    } else {
        sprintf(it->t72, D_001312A8, it->f10);
    }
    if (it->f14 == 0) {
        func_0813D8(it->t7C, func_0E2118(0x190E), 0xA);
    } else {
        sprintf(it->t7C, D_001312A8, it->f14);
    }
    if (it->f18 == 0) {
        func_0813D8(it->t86, func_0E2118(0x190E), 0xA);
    } else {
        sprintf(it->t86, D_001312A8, it->f18);
    }

    sprintf(it->t20, D_001312B0, it->f0 ? func_0E2118(0x1A4F) : func_0E2118(0x1A50));
    *(char *)(D_00137A28 + 0x17C) = 1;
    *(int *)(D_00137A28 + 0x180) = it->f8 + 0x10;
    *(int *)(D_00137A28 + 0x184) = it->f4;
    *(int *)(D_00137A28 + 0x18C) = it->fC;
    *(int *)(D_00137A28 + 0x190) = it->f14;
    *(int *)(D_00137A28 + 0x194) = it->f1C;
    *(int *)(D_00137A28 + 0x188) = it->f0;
    *(int *)(D_00137A28 + 0x198) = 0;
    if (*(int *)(D_00137A28 + 0x188) == 0) {
        *(int *)(D_00137A28 + 0x19C) = 0;
    } else {
        *(int *)(D_00137A28 + 0x19C) = 1;
    }
}
