/* RAC5 role
 * Symbol: func_02A4B0
 * Name: PickRandomWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: When the weapon timer expires, request a random eligible weapon other than
 *   the current one. Restart the timer at 125 ticks even if none qualify.
 * Evidence: func_02A158 checks option 7. The scan covers IDs 2 through 15, allows special
 *   cases 12 and 13 and passes the chosen ID to func_023B90.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x02A5A8
 */
extern char D_00235140[];
extern int D_001F4494;
extern int rand(void);
extern char *func_023CA8(char *g);
extern int func_023D20(char *g, unsigned int i);
extern char *func_024628(unsigned int i, int v);
extern void func_023B90(char *g, int v);

void func_02A4B0(void)
{
    int list[16];
    unsigned int i;
    int n;
    int cur;
    char *g;

    g = D_00235140;
    cur = *(int *)(g + 0x9A0);
    if (cur == 1) {
        return;
    }
    if (*(int *)(func_023CA8(g) + 4) != 2) {
        return;
    }
    if (--D_001F4494 > 0) {
        return;
    }
    n = 0;
    for (i = 2; i < 16; i++) {
        if (i == cur) {
            continue;
        }
        if (func_023D20(g, i) == 0) {
            continue;
        }
        if (*(int *)(func_024628(i, *(int *)(g + 0xF8)) + 0x40) != 0 || i == 13 || i == 12) {
            list[n++] = i;
        }
    }
    if (n != 0) {
        func_023B90(g, list[rand() % n]);
    }
    D_001F4494 = 125;
}
