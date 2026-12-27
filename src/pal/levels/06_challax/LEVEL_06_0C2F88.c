/* RAC5 role
 * Symbol: func_0C2F88
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_129DF0. D_00318B10 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3D00
 */
struct Obj;

extern char D_00318B10[];
extern char *D_001EFB00;
extern char *D_001EFB04;
extern char *D_001EFB08;
extern unsigned char D_001EFB10;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_128B80(int id);
extern int func_129DF0(void);
extern void func_12BD48(struct Obj *o);
extern void func_12BD98(struct Obj *o, int a);

void func_0C2F88(struct Obj *o)
{
    func_12BD48(o);
    sprintf(D_00318B10, func_128B80(0x1ACD), func_129DF0(), func_129DF0());
    D_001EFB00 = D_00318B10;
    D_001EFB04 = func_128B80(0x1758);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 0;
    func_12BD98(o, 0x18);
}
