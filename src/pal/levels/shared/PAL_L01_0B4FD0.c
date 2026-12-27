/* RAC5 role
 * Symbol: func_PAL_L01_0B4FD0
 * Name: SetHelpTextScale
 * Kind: descriptive
 * Subsystem: HUD / Help box
 * Confidence: medium
 * Behavior: Stores the text scale of one help box.
 * Evidence: The table has one float for each help slot. The one caller sets 0.9 for slot 0 right
 *   before it shows a help message there. The USA release has no such function.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B4FD0
 */
extern float D_001FC2E0[];

void func_PAL_L01_0B4FD0(int slot, float scale)
{
    D_001FC2E0[slot] = scale;
}
