/* RAC5 role
 * Symbol: func_0CE738
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0CF480
 */

extern char *func_0B0CD8(int mode);
extern int func_145310(int, const char *, void *);
extern int func_1455A8(int, int);
extern char D_0025C9D8[];
extern char *D_0023CB2C;

void func_0CE738(void)
{
    char *value = func_0B0CD8(0);
    int language;
    func_145310(0, D_0025C9D8, value);
    language = *(int *)(D_0023CB2C + 0x3c);
    if (language == 0)
        func_1455A8(0, 15);
    else
        func_1455A8(0, language + 1);
}
