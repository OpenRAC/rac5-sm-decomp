/* RAC5 role
 * Symbol: func_0E6240
 * Name: ReadLobbyPlayerValue
 * Kind: descriptive
 * Subsystem: Multiplayer / Lobby
 * Confidence: high
 * Behavior: Selects the requested player and looks up a value using the field at
 *   offset 0xFC8 plus one.
 * Evidence: func_090230 passes the player index. LEVEL_16_1136D0 uses the same
 *   explicit argument.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E6240, one USA placement
 */

/* LEVEL_20:0x0E6240 -- placement copy of LEVEL_16_1136D0.c. */
extern void *func_0E5858(int index);
extern int D_0011A920[];

int func_0E6240(int index)
{
    char *record = func_0E5858(index);
    return D_0011A920[*(int *)(record + 0xfc8) + 1];
}
