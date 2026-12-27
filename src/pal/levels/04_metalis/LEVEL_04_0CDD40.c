/* RAC5 role
 * Symbol: func_0CDD40
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_13E930 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CEAC8
 */
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern char D_0021A0D0;

struct Obj;
extern void func_141AF8(struct Obj *p);
extern int func_13E930(int id);
extern void func_141B48(struct Obj *p, int v);

void func_0CDD40(struct Obj *o)
{
    func_141AF8(o);
    D_0021A0C0 = func_13E930(0x1ACF);
    D_0021A0C4 = func_13E930(0x1758);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 0;
    func_141B48(o, 0x18);
}
