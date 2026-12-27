/* RAC5 role
 * Symbol: func_PAL_FE_015338
 * Name: LanguageLabel
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Returns the text number for the language at this cell.
 * Evidence: The renderer passes the result to func_01F778. The table has thirteen consecutive IDs.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015338
 */

extern int func_PAL_FE_015318(int column, int row);
extern int D_PAL_FE_00033848[];

int func_PAL_FE_015338(int column, int row)
{
    int language = func_PAL_FE_015318(column, row);
    return D_PAL_FE_00033848[language];
}
