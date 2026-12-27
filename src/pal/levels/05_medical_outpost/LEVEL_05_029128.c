/* RAC5 role
 * Symbol: func_029128
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_028DD0 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_022B28.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x029220
 */
extern char D_00220E40[];
extern int D_001E3814;
extern int rand(void);
extern char *func_022C40(char *g);
extern int func_022CB8(char *g, unsigned int i);
extern char *func_0235C0(unsigned int i, int v);
extern void func_022B28(char *g, int v);

void func_029128(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_00220E40;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_022C40(g) + 4) != 2) {
        return;
    }
    if (--D_001E3814 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_022CB8(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_0235C0(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_022B28(g, list[rand() % n]);
    }
    D_001E3814 = 125;
}
