/* RAC5 role
 * Symbol: func_PAL_FE_015388
 * Name: ApplyLanguage
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Stores the selected language and reloads menu text.
 * Evidence: The string loader reads the same menu field at offset 0x3C.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015388
 */

typedef struct {
    char pad[0x3C];
    unsigned int language;
} Menu;

extern Menu *D_00027E9C;
extern int func_PAL_FE_015318(int column, int row);
extern void func_PAL_FE_015368(void);
extern int D_PAL_FE_000313F8;
extern int D_PAL_FE_000313FC;

void func_PAL_FE_015388(void)
{
    D_00027E9C->language = func_PAL_FE_015318(D_PAL_FE_000313F8, D_PAL_FE_000313FC);
    func_PAL_FE_015368();
}
