/* RAC5 role
 * Symbol: func_0C4B60
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C58A8
 */

extern char *func_0A74F8(int mode);
extern int func_131C58(int, const char *, void *);
extern int func_131EF0(int, int);
extern char D_0021BCD8[];
extern char *D_001FCFAC;

void func_0C4B60(void)
{
    char *value = func_0A74F8(0);
    int language;
    func_131C58(0, D_0021BCD8, value);
    language = *(int *)(D_001FCFAC + 0x3c);
    if (language == 0)
        func_131EF0(0, 15);
    else
        func_131EF0(0, language + 1);
}
