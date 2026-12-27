/* RAC5 role
 * Symbol: func_11EEB8
 * Name: FindLastFreeProfile
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts occupied profiles and returns the last free slot, or -1 when both are
 *   taken.
 * Evidence: RunProfileMenu uses the result. Each clear flag in the two 0x5F8-byte records
 *   replaces the saved index, so two empty slots yield one.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1200F8
 */
/* RAC5 role
 * Symbol: func_11EF28
 * Name: SelectProfileSlot
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Records the chosen profile, refreshes the menu and shows text 0x191D without
 *   choices. Resets the profile menu to its initial state.
 * Evidence: FillPlayerListRow calls this routine. The slot selects a record in D_001950B8
 *   and RunProfileMenu reads the reset state D_002D3104.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x120168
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
extern struct Slot *D_001950B8;
extern int D_001AF180;
extern int D_001AF184;
extern int D_001AF188;
extern int D_001D13A8;
extern int D_002D3104;
extern void func_1215B8(void *p);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);

int func_11EEB8(void)
{
    struct Slot *p;
    int i;
    D_001AF180 = -1;
    D_001AF188 = 0;
    D_001AF184 = 0;
    p = D_001950B8;
    for (i = 0; i < 2; i++) {
        if (p[i].flag == 0)
            D_001AF180 = i;
        else
            D_001AF184++;
    }
    return D_001AF180;
}

void func_11EF28(int slot)
{
    *(int *)(D_001D13A8 + 0x174) = slot;
    func_1215B8((char *)D_001950B8 + (*(int *)(D_001D13A8 + 0x174) * 0x5F8 + 4));
    func_0C5B88(0, (const char *)(func_10E8A8(0x191D)), 0, 0);
    D_002D3104 = 0;
}
