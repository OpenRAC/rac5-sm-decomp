/* RAC5 role
 * Symbol: func_163A08
 * Name: UpdateBuryBlossomGuard
 * Kind: descriptive
 * Subsystem: Actors / Enemy behaviour
 * Confidence: medium
 * Behavior: Refreshes the Bury Blossom and sets a flag at one third of the animation
 *   when the secondary state is clear. Chooses its next guard state on completion.
 * Evidence: UpdateBuryBlossom calls this handler. It stores six before passing the low
 *   byte from ChooseGuardState to SetBuryBlossomState.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x164D40
 */
void func_163AA8(void *a);
float func_083378(void *a);
int func_0833A0(void *a, int b);
int func_163DC0(void *a);
void func_163700(void *a, int b, int c);

void func_163A08(char *a0)
{
    char *s1;
    int v;

    s1 = *(char **)(a0 + 0x58);
    func_163AA8(a0);
    if (*(unsigned char *)(a0 + 0x46) == 0) {
        if (0.33333334f <= func_083378(a0)) {
            *(int *)(a0 + 0x64) |= 0x40000;
        }
    }
    if (func_0833A0(a0, 0) != 0) {
        *(int *)(s1 + 0x68) = 6;
        v = func_163DC0(a0);
        func_163700(a0, *(unsigned char *)(a0 + 0x45), v & 0xFF);
    }
}
