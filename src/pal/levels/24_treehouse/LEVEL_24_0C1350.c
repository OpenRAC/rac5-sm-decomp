/* RAC5 role
 * Symbol: func_0C1350
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0D08A8 receives two null
 *   options before func_0D08E0 requests level 10.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2078
 */
struct Obj;
extern void func_12B178(struct Obj *p);
extern int func_127FB0(int id);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);

void func_0C1350(struct Obj *p)
{
    func_12B178(p);
    func_0D08A8(0, (const char *)(func_127FB0(0x1AB1)), 0, 0);
    func_0D08E0(10);
}
