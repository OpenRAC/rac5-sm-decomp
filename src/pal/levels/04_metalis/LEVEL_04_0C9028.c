/* RAC5 role
 * Symbol: func_0C9028
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C9D70
 */

extern char *func_0AB5F0(int mode);
extern int func_140258(int, const char *, void *);
extern int func_1404F0(int, int);
extern char D_0022C6D8[];
extern char *D_0020D12C;

void func_0C9028(void)
{
    char *value = func_0AB5F0(0);
    int language;
    func_140258(0, D_0022C6D8, value);
    language = *(int *)(D_0020D12C + 0x3c);
    if (language == 0)
        func_1404F0(0, 15);
    else
        func_1404F0(0, language + 1);
}
