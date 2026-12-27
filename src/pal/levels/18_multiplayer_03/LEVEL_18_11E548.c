/* RAC5 role
 * Symbol: func_11E548
 * Name: FindLastFreeProfile
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts occupied profiles and returns the last free slot, or -1 when both are
 *   taken.
 * Evidence: RunProfileMenu uses the result. Each clear flag in the two 0x5F8-byte records
 *   replaces the saved index, so two empty slots yield one.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11F788
 */
/* RAC5 role
 * Symbol: func_11E5B8
 * Name: SelectProfileSlot
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Records the chosen profile, refreshes the menu and shows text 0x191D without
 *   choices. Resets the profile menu to its initial state.
 * Evidence: FillPlayerListRow calls this routine. The slot selects a record in D_001A2F38
 *   and RunProfileMenu reads the reset state D_002E2184.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11F7F8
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
extern struct Slot *D_001A2F38;
extern int D_001BD008;
extern int D_001BD00C;
extern int D_001BD010;
extern int D_001E0428;
extern int D_002E2184;
extern void func_120C48(void *p);
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);

int func_11E548(void)
{
    struct Slot *p;
    int i;
    D_001BD008 = -1;
    D_001BD010 = 0;
    D_001BD00C = 0;
    p = D_001A2F38;
    for (i = 0; i < 2; i++) {
        if (p[i].flag == 0)
            D_001BD008 = i;
        else
            D_001BD00C++;
    }
    return D_001BD008;
}

void func_11E5B8(int slot)
{
    *(int *)(D_001E0428 + 0x174) = slot;
    func_120C48((char *)D_001A2F38 + (*(int *)(D_001E0428 + 0x174) * 0x5F8 + 4));
    func_0C5620(0, (const char *)(func_10DFE0(0x191D)), 0, 0);
    D_002E2184 = 0;
}
