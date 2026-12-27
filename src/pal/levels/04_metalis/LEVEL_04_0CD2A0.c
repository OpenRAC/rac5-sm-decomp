/* RAC5 role
 * Symbol: func_0CD2A0
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0DC800 receives two null
 *   options before func_0DC838 requests level 10.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE028
 */
struct Obj;
extern void func_141AF8(struct Obj *p);
extern int func_13E930(int id);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);

void func_0CD2A0(struct Obj *p)
{
    func_141AF8(p);
    func_0DC800(0, (const char *)(func_13E930(0x1AB1)), 0, 0);
    func_0DC838(10);
}
