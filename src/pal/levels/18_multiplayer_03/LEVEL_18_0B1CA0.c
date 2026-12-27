/* RAC5 role
 * Symbol: func_0B1CA0
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B2980
 */

extern char *func_0946D0(int mode);
extern int func_10F7F8(int, const char *, void *);
extern int func_10FA90(int, int);
extern char D_001C9018[];
extern char *D_001A2F34;

void func_0B1CA0(void)
{
    char *value = func_0946D0(0);
    int language;
    func_10F7F8(0, D_001C9018, value);
    language = *(int *)(D_001A2F34 + 0x3c);
    if (language == 0)
        func_10FA90(0, 15);
    else
        func_10FA90(0, language + 1);
}
