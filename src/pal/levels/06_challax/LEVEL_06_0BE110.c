/* RAC5 role
 * Symbol: func_0BE110
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0BEE48
 */

extern char *func_0A0BB0(int mode);
extern int func_12A4A8(int, const char *, void *);
extern int func_12A740(int, int);
extern char D_00201BD8[];
extern char *D_001E2EAC;

void func_0BE110(void)
{
    char *value = func_0A0BB0(0);
    int language;
    func_12A4A8(0, D_00201BD8, value);
    language = *(int *)(D_001E2EAC + 0x3c);
    if (language == 0)
        func_12A740(0, 15);
    else
        func_12A740(0, language + 1);
}
