/* RAC5 role
 * Symbol: func_0C3810
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C4558
 */

extern char *func_0A63E0(int mode);
extern int func_133DD8(int, const char *, void *);
extern int func_134070(int, int);
extern char D_00212D58[];
extern char *D_001F3FAC;

void func_0C3810(void)
{
    char *value = func_0A63E0(0);
    int language;
    func_133DD8(0, D_00212D58, value);
    language = *(int *)(D_001F3FAC + 0x3c);
    if (language == 0)
        func_134070(0, 15);
    else
        func_134070(0, language + 1);
}
