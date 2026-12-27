/* RAC5 role
 * Symbol: func_0C8470
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_131AE8. D_00346C10 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C91F8
 */
struct Obj;

extern char D_00346C10[];
extern char *D_00219280;
extern char *D_00219284;
extern char *D_00219288;
extern unsigned char D_00219290;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_130878(int id);
extern int func_131AE8(void);
extern void func_133A40(struct Obj *o);
extern void func_133A90(struct Obj *o, int a);

void func_0C8470(struct Obj *o)
{
    func_133A40(o);
    sprintf(D_00346C10, func_130878(0x1ACD), func_131AE8(), func_131AE8());
    D_00219280 = D_00346C10;
    D_00219284 = func_130878(0x1758);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 0;
    func_133A90(o, 0x18);
}
