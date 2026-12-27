/* RAC5 role
 * Symbol: func_PAL_FE_015318
 * Name: ReadLanguageGrid
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Returns the language number at the given column and row.
 * Evidence: The menu uses four columns. The icon table marks unused cells with zero.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015318
 */

extern int D_PAL_FE_00031390[4][4];

int func_PAL_FE_015318(int column, int row)
{
    return D_PAL_FE_00031390[row][column];
}
