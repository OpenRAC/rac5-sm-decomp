/* RAC5 role
 * Symbol: func_0C35F8
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C4340
 */

extern char *func_0A6160(int mode);
extern int func_1321A0(int, const char *, void *);
extern int func_132438(int, int);
extern char D_0022BC58[];
extern char *D_0020C62C;

void func_0C35F8(void)
{
    char *value = func_0A6160(0);
    int language;
    func_1321A0(0, D_0022BC58, value);
    language = *(int *)(D_0020C62C + 0x3c);
    if (language == 0)
        func_132438(0, 15);
    else
        func_132438(0, language + 1);
}
