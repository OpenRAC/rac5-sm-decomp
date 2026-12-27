/* RAC5 role
 * Symbol: func_0C1DB8
 * Name: SetStreamLanguage
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Initializes stream zero and selects 15 for language zero or the language plus one otherwise.
 * Evidence: The call to func_134070 follows func_133DD8 and reads settings at offset 0x3C.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C2AF0
 */

extern char *func_0A49A0(int mode);
extern int func_12F750(int, const char *, void *);
extern int func_12F9E8(int, int);
extern char D_00201C58[];
extern char *D_001E332C;

void func_0C1DB8(void)
{
    char *value = func_0A49A0(0);
    int language;
    func_12F750(0, D_00201C58, value);
    language = *(int *)(D_001E332C + 0x3c);
    if (language == 0)
        func_12F9E8(0, 15);
    else
        func_12F9E8(0, language + 1);
}
