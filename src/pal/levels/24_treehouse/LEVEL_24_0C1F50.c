/* RAC5 role
 * Symbol: func_0C1F50
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_129220. D_002F7C50 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2C78
 */
struct Obj;

extern char D_002F7C50[];
extern char *D_001D1880;
extern char *D_001D1884;
extern char *D_001D1888;
extern unsigned char D_001D1890;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_127FB0(int id);
extern int func_129220(void);
extern void func_12B178(struct Obj *o);
extern void func_12B1C8(struct Obj *o, int a);

void func_0C1F50(struct Obj *o)
{
    func_12B178(o);
    sprintf(D_002F7C50, func_127FB0(0x1ACD), func_129220(), func_129220());
    D_001D1880 = D_002F7C50;
    D_001D1884 = func_127FB0(0x1758);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 0;
    func_12B1C8(o, 0x18);
}
