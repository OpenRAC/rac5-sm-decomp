/* RAC5 role
 * Symbol: func_0B56D0
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0C5620 receives two null
 *   options before func_0C5658 requests level 10.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B63C8
 */
struct Obj;
extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);

void func_0B56D0(struct Obj *p)
{
    func_1109F8(p);
    func_0C5620(0, (const char *)(func_10DFE0(0x1AB1)), 0, 0);
    func_0C5658(10);
}
