/* RAC5 role
 * Symbol: func_0B2CC8
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B39A8
 */

extern char *func_0956C0(int mode);
extern int func_110B48(int, const char *, void *);
extern int func_110DE0(int, int);
extern char D_001C7A98[];
extern char *D_001A1AB4;

void func_0B2CC8(void)
{
    char *value = func_0956C0(0);
    int language;
    func_110B48(0, D_001C7A98, value);
    language = *(int *)(D_001A1AB4 + 0x3c);
    if (language == 0)
        func_110DE0(0, 15);
    else
        func_110DE0(0, language + 1);
}
