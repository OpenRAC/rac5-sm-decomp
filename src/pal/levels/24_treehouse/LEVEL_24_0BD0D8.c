/* RAC5 role
 * Symbol: func_0BD0D8
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BDDC0
 */

extern char *func_09FC58(int mode);
extern int func_1298D8(int, const char *, void *);
extern int func_129B70(int, int);
extern char D_001E3AD8[];
extern char *D_001C4C2C;

void func_0BD0D8(void)
{
    char *value = func_09FC58(0);
    int language;
    func_1298D8(0, D_001E3AD8, value);
    language = *(int *)(D_001C4C2C + 0x3c);
    if (language == 0)
        func_129B70(0, 15);
    else
        func_129B70(0, language + 1);
}
