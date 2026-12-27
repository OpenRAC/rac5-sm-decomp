/* RAC5 role
 * Symbol: func_0A80D0
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0B7590 receives two null
 *   options before func_0B75C8 requests level 10.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A8DA8
 */
struct Obj;
extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);

void func_0A80D0(struct Obj *p)
{
    func_0F4540(p);
    func_0B7590(0, (const char *)(func_0F1378(0x1AB1)), 0, 0);
    func_0B75C8(10);
}
