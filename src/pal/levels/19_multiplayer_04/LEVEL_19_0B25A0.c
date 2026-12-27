/* RAC5 role
 * Symbol: func_0B25A0
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B3280
 */

extern char *func_094F50(int mode);
extern int func_1111E8(int, const char *, void *);
extern int func_111480(int, int);
extern char D_001C8C98[];
extern char *D_001A2C34;

void func_0B25A0(void)
{
    char *value = func_094F50(0);
    int language;
    func_1111E8(0, D_001C8C98, value);
    language = *(int *)(D_001A2C34 + 0x3c);
    if (language == 0)
        func_111480(0, 15);
    else
        func_111480(0, language + 1);
}
