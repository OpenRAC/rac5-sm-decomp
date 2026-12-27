/* RAC5 role
 * Symbol: func_0F1590
 * Name: FindLastFreeProfile
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts occupied profiles and returns the last free slot, or -1 when both are
 *   taken.
 * Evidence: RunProfileMenu uses the result. Each clear flag in the two 0x5F8-byte records
 *   replaces the saved index, so two empty slots yield one.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F2770
 */
/* RAC5 role
 * Symbol: func_0F1600
 * Name: SelectProfileSlot
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Records the chosen profile, refreshes the menu and shows text 0x191D without
 *   choices. Resets the profile menu to its initial state.
 * Evidence: FillPlayerListRow calls this routine. The slot selects a record in D_00104198
 *   and RunProfileMenu reads the reset state D_00205344.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F27E0
 */
struct Slot {
    int pad0;
    char flag;
    char pad5[0x5F8 - 5];
};
struct Sel {
    char pad0[0x174];
    int cur;
};
extern struct Slot *D_00104198;
extern int D_0011E228;
extern int D_0011E22C;
extern int D_0011E230;
extern int D_00137A28;
extern int D_00205344;
extern void func_0F3C90(void *p);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);

int func_0F1590(void)
{
    struct Slot *p;
    int i;
    D_0011E228 = -1;
    D_0011E230 = 0;
    D_0011E22C = 0;
    p = D_00104198;
    for (i = 0; i < 2; i++) {
        if (p[i].flag == 0)
            D_0011E228 = i;
        else
            D_0011E22C++;
    }
    return D_0011E228;
}

void func_0F1600(int slot)
{
    *(int *)(D_00137A28 + 0x174) = slot;
    func_0F3C90((char *)D_00104198 + (*(int *)(D_00137A28 + 0x174) * 0x5F8 + 4));
    func_0B0B78(0, (const char *)(func_0E2118(0x191D)), 0, 0);
    D_00205344 = 0;
}
