/* RAC5 role
 * Symbol: func_023C88
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_023930 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_01E018.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x023CF0
 */
extern char D_0017D2C0[];
extern int D_00149114;
extern int rand(void);
extern char *func_01E130(char *g);
extern int func_01E1A8(char *g, unsigned int i);
extern char *func_01E990(unsigned int i, int v);
extern void func_01E018(char *g, int v);

void func_023C88(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_0017D2C0;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_01E130(g) + 4) != 2) {
        return;
    }
    if (--D_00149114 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_01E1A8(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_01E990(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_01E018(g, list[rand() % n]);
    }
    D_00149114 = 125;
}
