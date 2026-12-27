/* RAC5 role
 * Symbol: func_02AA28
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_02A6D0 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_0242A8.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x02AB20
 */
extern char D_002843D0[];
extern int D_0023D014;
extern int rand(void);
extern char *func_0243C0(char *g);
extern int func_024438(char *g, unsigned int i);
extern char *func_024EA8(unsigned int i, int v);
extern void func_0242A8(char *g, int v);

void func_02AA28(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_002843D0;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_0243C0(g) + 4) != 2) {
        return;
    }
    if (--D_0023D014 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_024438(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_024EA8(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_0242A8(g, list[rand() % n]);
    }
    D_0023D014 = 125;
}
