/* RAC5 role
 * Symbol: func_0B5FD0
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0C5F20 receives two null
 *   options before func_0C5F58 requests level 10.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6CC8
 */
struct Obj;
extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);

void func_0B5FD0(struct Obj *p)
{
    func_1123E8(p);
    func_0C5F20(0, (const char *)(func_10F9D0(0x1AB1)), 0, 0);
    func_0C5F58(10);
}
