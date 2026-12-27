/* RAC5 role
 * Symbol: func_02AC78
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_02A920 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_0244F0.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x02AD70
 */
extern char D_0024C650[];
extern int D_00209114;
extern int rand(void);
extern char *func_024608(char *g);
extern int func_024680(char *g, unsigned int i);
extern char *func_024F88(unsigned int i, int v);
extern void func_0244F0(char *g, int v);

void func_02AC78(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_0024C650;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_024608(g) + 4) != 2) {
        return;
    }
    if (--D_00209114 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_024680(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_024F88(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_0244F0(g, list[rand() % n]);
    }
    D_00209114 = 125;
}
