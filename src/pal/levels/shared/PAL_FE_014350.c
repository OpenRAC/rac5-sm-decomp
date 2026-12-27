/* RAC5 role
 * Symbol: func_PAL_FE_014350
 * Name: RequestWindowSize
 * Kind: descriptive
 * Subsystem: Window layout
 * Confidence: high
 * Behavior: Stores the number of the window size that the next layout takes.
 * Evidence: The window layout reads the same word as its pending size index. Its European version
 *   asks for size 5 when text 0x1ACE is shown in language 4. The USA release keeps the same
 *   function only in the three modules that call it (LEVEL_04:0x0DBFD8).
 * Scope: SCES_550.19, FRONTEND.REL + 0x014350
 */
extern unsigned int D_000301B0;

void func_PAL_FE_014350(unsigned int index)
{
    D_000301B0 = index;
}
