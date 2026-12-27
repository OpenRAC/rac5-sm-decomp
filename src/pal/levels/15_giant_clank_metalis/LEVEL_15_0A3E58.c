/* RAC5 role
 * Symbol: func_0A3E58
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A4AF0
 */

extern char *func_086CA8(int mode);
extern int func_0F2CA0(int, const char *, void *);
extern int func_0F2F38(int, int);
extern char D_001674D8[];
extern char *D_00148C2C;

void func_0A3E58(void)
{
    char *value = func_086CA8(0);
    int language;
    func_0F2CA0(0, D_001674D8, value);
    language = *(int *)(D_00148C2C + 0x3c);
    if (language == 0)
        func_0F2F38(0, 15);
    else
        func_0F2F38(0, language + 1);
}
