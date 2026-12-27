/* RAC5 role
 * Symbol: func_09D1F8
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x09DE68
 */

extern char *func_07FDB8(int mode);
extern int func_0E3930(int, const char *, void *);
extern int func_0E3BC8(int, int);
extern char D_00128B18[];
extern char *D_00104194;

void func_09D1F8(void)
{
    char *value = func_07FDB8(0);
    int language;
    func_0E3930(0, D_00128B18, value);
    language = *(int *)(D_00104194 + 0x3c);
    if (language == 0)
        func_0E3BC8(0, 15);
    else
        func_0E3BC8(0, language + 1);
}
