/* RAC5 role
 * Symbol: func_11FDF8
 * Name: FindLastFreeProfile
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts occupied profiles and returns the last free slot, or -1 when both are
 *   taken.
 * Evidence: RunProfileMenu uses the result. Each clear flag in the two 0x5F8-byte records
 *   replaces the saved index, so two empty slots yield one.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x121038
 */
/* RAC5 role
 * Symbol: func_11FE68
 * Name: SelectProfileSlot
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Records the chosen profile, refreshes the menu and shows text 0x191D without
 *   choices. Resets the profile menu to its initial state.
 * Evidence: FillPlayerListRow calls this routine. The slot selects a record in D_001A2C38
 *   and RunProfileMenu reads the reset state D_002E1F84.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1210A8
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
extern struct Slot *D_001A2C38;
extern int D_001BCD00;
extern int D_001BCD04;
extern int D_001BCD08;
extern int D_001E0228;
extern int D_002E1F84;
extern void func_1224F8(void *p);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);

int func_11FDF8(void)
{
    struct Slot *p;
    int i;
    D_001BCD00 = -1;
    D_001BCD08 = 0;
    D_001BCD04 = 0;
    p = D_001A2C38;
    for (i = 0; i < 2; i++) {
        if (p[i].flag == 0)
            D_001BCD00 = i;
        else
            D_001BCD04++;
    }
    return D_001BCD00;
}

void func_11FE68(int slot)
{
    *(int *)(D_001E0228 + 0x174) = slot;
    func_1224F8((char *)D_001A2C38 + (*(int *)(D_001E0228 + 0x174) * 0x5F8 + 4));
    func_0C5F20(0, (const char *)(func_10F9D0(0x191D)), 0, 0);
    D_002E1F84 = 0;
}
