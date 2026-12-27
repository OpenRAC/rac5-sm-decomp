/* RAC5 role
 * Symbol: func_028898
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_028540 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_022130.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x028990
 */
extern char D_00221EC0[];
extern int D_001E3394;
extern int rand(void);
extern char *func_022248(char *g);
extern int func_0222C0(char *g, unsigned int i);
extern char *func_022D30(unsigned int i, int v);
extern void func_022130(char *g, int v);

void func_028898(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_00221EC0;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_022248(g) + 4) != 2) {
        return;
    }
    if (--D_001E3394 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_0222C0(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_022D30(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_022130(g, list[rand() % n]);
    }
    D_001E3394 = 125;
}
