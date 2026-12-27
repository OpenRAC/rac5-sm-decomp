/* RAC5 role
 * Symbol: func_0B66F8
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0C6648 receives two null
 *   options before func_0C6680 requests level 10.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B73F0
 */
struct Obj;
extern void func_111D48(struct Obj *p);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);

void func_0B66F8(struct Obj *p)
{
    func_111D48(p);
    func_0C6648(0, (const char *)(func_10F330(0x1AB1)), 0, 0);
    func_0C6680(10);
}
