/* RAC5 role
 * Symbol: func_0C7870
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0D6D38 receives two null
 *   options before func_0D6D70 requests level 10.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C85F8
 */
struct Obj;
extern void func_133A40(struct Obj *p);
extern int func_130878(int id);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a);

void func_0C7870(struct Obj *p)
{
    func_133A40(p);
    func_0D6D38(0, (const char *)(func_130878(0x1AB1)), 0, 0);
    func_0D6D70(10);
}
