/* RAC5 role
 * Symbol: func_0C5870
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0C65B8
 */

extern char *func_0A83E0(int mode);
extern int func_136DD8(int, const char *, void *);
extern int func_137070(int, int);
extern char D_00227A58[];
extern char *D_002082AC;

void func_0C5870(void)
{
    char *value = func_0A83E0(0);
    int language;
    func_136DD8(0, D_00227A58, value);
    language = *(int *)(D_002082AC + 0x3c);
    if (language == 0)
        func_137070(0, 15);
    else
        func_137070(0, language + 1);
}
