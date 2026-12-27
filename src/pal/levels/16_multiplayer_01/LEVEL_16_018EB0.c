/* RAC5 role
 * Symbol: func_018EB0
 * Name: LeaveGameMode
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Set the current menu record to 16 for mode 1, restore sound for mode 6 or
 *   enable the swirl effect when leaving mode 5 on level 5.
 * Evidence: func_01A938 calls this during a change of mode. func_0BB818 resumes
 *   positional sounds and streams. Mode 5 writes g_RENDEREFFECT_SWIRLY_Active.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x018ED8
 */
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern int D_001DE8E8;
extern int D_001D04A0;
extern void func_0B93E0(int a);
extern void func_0AA880(void);

void func_018EB0(void)
{
    switch (D_001DE8E8) {
    case 1:
        func_0B93E0(0x10);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        func_0AA880();
        break;
    case 5:
        if (D_001D04A0 == 5) {
            g_RENDEREFFECT_SWIRLY_Active = 1;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
}
