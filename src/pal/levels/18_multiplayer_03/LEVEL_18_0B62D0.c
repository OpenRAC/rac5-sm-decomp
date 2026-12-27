/* RAC5 role
 * Symbol: func_0B62D0
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_10F138. D_0027A050 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6FC8
 */
struct Obj;

extern char D_0027A050[];
extern char *D_001B00F8;
extern char *D_001B00FC;
extern char *D_001B0100;
extern unsigned char D_001B0108;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_10DFE0(int id);
extern int func_10F138(void);
extern void func_1109F8(struct Obj *o);
extern void func_110A48(struct Obj *o, int a);

void func_0B62D0(struct Obj *o)
{
    func_1109F8(o);
    sprintf(D_0027A050, func_10DFE0(0x1ACD), func_10F138(), func_10F138());
    D_001B00F8 = D_0027A050;
    D_001B00FC = func_10DFE0(0x1758);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 0;
    func_110A48(o, 0x18);
}
