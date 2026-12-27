/* RAC5 role
 * Symbol: func_0B1CC0
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B2998
 */

extern char *func_0949F0(int mode);
extern int func_10B2A8(int, const char *, void *);
extern int func_10B540(int, int);
extern char D_001701D8[];
extern char *D_0015332C;

void func_0B1CC0(void)
{
    char *value = func_0949F0(0);
    int language;
    func_10B2A8(0, D_001701D8, value);
    language = *(int *)(D_0015332C + 0x3c);
    if (language == 0)
        func_10B540(0, 15);
    else
        func_10B540(0, language + 1);
}
