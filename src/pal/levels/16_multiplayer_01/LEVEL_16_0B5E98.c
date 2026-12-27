/* RAC5 role
 * Symbol: func_0B5E98
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001AEC88 gates the card check. func_0C6648 receives the three strings and
 *   func_0C6150 supplies the choice saved in D_001AEC84.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B6B90
 */
extern unsigned char D_001AEC88;
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned int D_001AEC84;
extern int func_10FC58(int unused);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a0);
extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int a0);
extern void func_111DE0(char *record);

void func_0B5E98(char *o)
{
    unsigned int n;

    if (D_001AEC88 != 0) {
        if (func_10FC58(0) == 0) {
            func_0C6428(0);
            func_111DE0(o);
            return;
        }
    }
    func_0C6648(3, (const char *)D_001AEC78, (const char *)D_001AEC7C, (const char *)D_001AEC80);
    func_0C6680(10);
    D_001AEC84 = func_0C6150();
    if (func_0C6160() != 0) {
        n = func_0C6150();
        if (n != 0) {
            if (n < 3) {
                func_0C6428(0);
                func_111DE0(o);
            }
        } else {
            func_0C6680(4);
        }
    } else {
        func_111DE0(o);
    }
}
