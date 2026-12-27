/* RAC5 role
 * Symbol: func_11F490
 * Name: FindLastFreeProfile
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts occupied profiles and returns the last free slot, or -1 when both are
 *   taken.
 * Evidence: RunProfileMenu uses the result. Each clear flag in the two 0x5F8-byte records
 *   replaces the saved index, so two empty slots yield one.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x1206D0
 */
/* RAC5 role
 * Symbol: func_11F500
 * Name: SelectProfileSlot
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Records the chosen profile, refreshes the menu and shows text 0x191D without
 *   choices. Resets the profile menu to its initial state.
 * Evidence: FillPlayerListRow calls this routine. The slot selects a record in D_001A1AB8
 *   and RunProfileMenu reads the reset state D_002E1E04.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x120740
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
extern struct Slot *D_001A1AB8;
extern int D_001BBB88;
extern int D_001BBB8C;
extern int D_001BBB90;
extern int D_001E00A8;
extern int D_002E1E04;
extern void func_121B90(void *p);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);

int func_11F490(void)
{
    struct Slot *p;
    int i;
    D_001BBB88 = -1;
    D_001BBB90 = 0;
    D_001BBB8C = 0;
    p = D_001A1AB8;
    for (i = 0; i < 2; i++) {
        if (p[i].flag == 0)
            D_001BBB88 = i;
        else
            D_001BBB8C++;
    }
    return D_001BBB88;
}

void func_11F500(int slot)
{
    *(int *)(D_001E00A8 + 0x174) = slot;
    func_121B90((char *)D_001A1AB8 + (*(int *)(D_001E00A8 + 0x174) * 0x5F8 + 4));
    func_0C6648(0, (const char *)(func_10F330(0x191D)), 0, 0);
    D_002E1E04 = 0;
}
