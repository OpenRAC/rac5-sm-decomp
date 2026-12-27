/* RAC5 role
 * Symbol: func_PAL_FE_0152F8
 * Name: ReadIconGrid
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Returns the icon number at the given column and row.
 * Evidence: The menu uses four columns. The icon table marks unused cells with zero.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0152F8
 */

extern int D_PAL_FE_00031350[4][4];

int func_PAL_FE_0152F8(int column, int row)
{
    return D_PAL_FE_00031350[row][column];
}
