/* RAC5 role
 * Symbol: func_028020
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_027CC8 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_021D38.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0280B8
 */
extern char D_002025C0[];
extern int D_001C7894;
extern int rand(void);
extern char *func_021E50(char *g);
extern int func_021EC8(char *g, unsigned int i);
extern char *func_0226C8(unsigned int i, int v);
extern void func_021D38(char *g, int v);

void func_028020(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_002025C0;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_021E50(g) + 4) != 2) {
        return;
    }
    if (--D_001C7894 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_021EC8(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_0226C8(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_021D38(g, list[rand() % n]);
    }
    D_001C7894 = 125;
}
