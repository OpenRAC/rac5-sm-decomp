/* RAC5 role
 * Symbol: func_0B2208
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B2EE8
 */

extern char *func_094BB8(int mode);
extern int func_1100C0(int, const char *, void *);
extern int func_110358(int, int);
extern char D_001BAF18[];
extern char *D_001950B4;

void func_0B2208(void)
{
    char *value = func_094BB8(0);
    int language;
    func_1100C0(0, D_001BAF18, value);
    language = *(int *)(D_001950B4 + 0x3c);
    if (language == 0)
        func_110358(0, 15);
    else
        func_110358(0, language + 1);
}
