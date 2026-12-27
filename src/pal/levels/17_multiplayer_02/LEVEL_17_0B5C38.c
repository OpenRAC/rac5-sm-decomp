/* RAC5 role
 * Symbol: func_0B5C38
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0C5B88 receives two null
 *   options before func_0C5BC0 requests level 10.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6930
 */
struct Obj;
extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);

void func_0B5C38(struct Obj *p)
{
    func_1112C0(p);
    func_0C5B88(0, (const char *)(func_10E8A8(0x1AB1)), 0, 0);
    func_0C5BC0(10);
}
