/* RAC5 role
 * Symbol: func_0604D8
 * Name: CheckAimHold
 * Kind: descriptive
 * Subsystem: Shared / Third person aiming
 * Confidence: high
 * Behavior: Trigger aiming once after seven consecutive button checks with the aim mask
 *   set and a camera available. Reset the counter and latch on release.
 * Evidence: ChoosePlayerStateFromPad requests state 35 on success. The integer count must
 *   reach 6.6667995 and flag bit 5 prevents the check.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x060600
 */
extern char *D_0015332C;

extern void func_0319C0(void *o);
extern int func_000F18(int a0);
extern int func_0A4570(int a0);

int func_0604D8(char *a0, unsigned int *a1)
{
    unsigned int pad;
    int st;

    if ((unsigned char)(*(unsigned long long *)(a0 + 0xF10) >> 5) & 1) {
        return 0;
    }
    pad = *a1;
    st = *(int *)(D_0015332C + 0x24);
    if ((pad & ((st == 2) ? 0x400 : 0x100)) != ((st == 2) ? 0x400 : 0x100)) {
        *(int *)(a0 + 0xEF8) = 0;
        *(unsigned long long *)(a0 + 0xF10) = *(unsigned long long *)(a0 + 0xF10) & ~1ULL;
        return 0;
    }
    if (!(*(unsigned char *)(a0 + 0xF10) & 1)) {
        *(unsigned int *)(a0 + 0xEF8) = *(unsigned int *)(a0 + 0xEF8) + 1;
        if (!((float)*(unsigned int *)(a0 + 0xEF8) < 6.6667995f)) {
            *(unsigned long long *)(a0 + 0xF10) = *(unsigned long long *)(a0 + 0xF10) | 1;
            func_0319C0(a0);
            if (func_000F18(0) != 0) {
                func_0A4570(1);
                return 1;
            }
        }
    }
    return 0;
}
