/* RAC5 role
 * Symbol: func_0C6C30
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_12F098. D_00317C50 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C79A8
 */
struct Obj;

extern char D_00317C50[];
extern char *D_001EFF80;
extern char *D_001EFF84;
extern char *D_001EFF88;
extern unsigned char D_001EFF90;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_12DE28(int id);
extern int func_12F098(void);
extern void func_130FF0(struct Obj *o);
extern void func_131040(struct Obj *o, int a);

void func_0C6C30(struct Obj *o)
{
    func_130FF0(o);
    sprintf(D_00317C50, func_12DE28(0x1ACD), func_12F098(), func_12F098());
    D_001EFF80 = D_00317C50;
    D_001EFF84 = func_12DE28(0x1758);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 0;
    func_131040(o, 0x18);
}
