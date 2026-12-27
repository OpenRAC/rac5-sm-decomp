/* RAC5 role
 * Symbol: func_0C5938
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_12C6B8. D_00313510 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C66C0
 */
struct Obj;

extern char D_00313510[];
extern char *D_001EAA00;
extern char *D_001EAA04;
extern char *D_001EAA08;
extern unsigned char D_001EAA10;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_12B448(int id);
extern int func_12C6B8(void);
extern void func_12E610(struct Obj *o);
extern void func_12E660(struct Obj *o, int a);

void func_0C5938(struct Obj *o)
{
    func_12E610(o);
    sprintf(D_00313510, func_12B448(0x1ACD), func_12C6B8(), func_12C6B8());
    D_001EAA00 = D_00313510;
    D_001EAA04 = func_12B448(0x1758);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 0;
    func_12E660(o, 0x18);
}
