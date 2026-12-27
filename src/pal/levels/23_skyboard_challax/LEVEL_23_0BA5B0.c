/* RAC5 role
 * Symbol: func_0BA5B0
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BB288
 */

extern char *func_09D150(int mode);
extern int func_125550(int, const char *, void *);
extern int func_1257E8(int, int);
extern char D_001E5ED8[];
extern char *D_001C73AC;

void func_0BA5B0(void)
{
    char *value = func_09D150(0);
    int language;
    func_125550(0, D_001E5ED8, value);
    language = *(int *)(D_001C73AC + 0x3c);
    if (language == 0)
        func_1257E8(0, 15);
    else
        func_1257E8(0, language + 1);
}
