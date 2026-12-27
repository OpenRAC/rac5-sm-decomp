/* RAC5 role
 * Symbol: func_0C6030
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0D54F8 receives two null
 *   options before func_0D5530 requests level 10.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6DA8
 */
struct Obj;
extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int id);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);

void func_0C6030(struct Obj *p)
{
    func_130FF0(p);
    func_0D54F8(0, (const char *)(func_12DE28(0x1AB1)), 0, 0);
    func_0D5530(10);
}
