/* RAC5 role
 * Symbol: func_0B4E70
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001B0108 gates the card check. func_0C5620 receives the three strings and
 *   func_0C5128 supplies the choice saved in D_001B0104.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B5B68
 */
extern unsigned char D_001B0108;
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned int D_001B0104;
extern int func_10E908(int unused);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a0);
extern unsigned int func_0C5128(void);
extern unsigned int func_0C5138(void);
extern void func_0C5400(int a0);
extern void func_110A90(char *record);

void func_0B4E70(char *o)
{
    unsigned int n;

    if (D_001B0108 != 0) {
        if (func_10E908(0) == 0) {
            func_0C5400(0);
            func_110A90(o);
            return;
        }
    }
    func_0C5620(3, (const char *)D_001B00F8, (const char *)D_001B00FC, (const char *)D_001B0100);
    func_0C5658(10);
    D_001B0104 = func_0C5128();
    if (func_0C5138() != 0) {
        n = func_0C5128();
        if (n != 0) {
            if (n < 3) {
                func_0C5400(0);
                func_110A90(o);
            }
        } else {
            func_0C5658(4);
        }
    } else {
        func_110A90(o);
    }
}
