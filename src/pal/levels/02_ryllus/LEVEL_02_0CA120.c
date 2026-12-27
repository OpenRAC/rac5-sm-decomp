/* RAC5 role
 * Symbol: func_0CA120
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CAE68
 */

extern char *func_0ACCF0(int mode);
extern int func_13A188(int, const char *, void *);
extern int func_13A420(int, int);
extern char D_00227CD8[];
extern char *D_00208C2C;

void func_0CA120(void)
{
    char *value = func_0ACCF0(0);
    int language;
    func_13A188(0, D_00227CD8, value);
    language = *(int *)(D_00208C2C + 0x3c);
    if (language == 0)
        func_13A420(0, 15);
    else
        func_13A420(0, language + 1);
}
