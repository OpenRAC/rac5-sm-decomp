/* RAC5 role
 * Symbol: func_0C0AC0
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C1808
 */

extern char *func_0A3690(int mode);
extern int func_12CD70(int, const char *, void *);
extern int func_12D008(int, int);
extern char D_001FC958[];
extern char *D_001DDDAC;

void func_0C0AC0(void)
{
    char *value = func_0A3690(0);
    int language;
    func_12CD70(0, D_001FC958, value);
    language = *(int *)(D_001DDDAC + 0x3c);
    if (language == 0)
        func_12D008(0, 15);
    else
        func_12D008(0, language + 1);
}
