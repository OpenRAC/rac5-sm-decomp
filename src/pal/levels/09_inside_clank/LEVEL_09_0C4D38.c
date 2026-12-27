/* RAC5 role
 * Symbol: func_0C4D38
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0D4200 receives two null
 *   options before func_0D4238 requests level 10.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5AC0
 */
struct Obj;
extern void func_12E610(struct Obj *p);
extern int func_12B448(int id);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);

void func_0C4D38(struct Obj *p)
{
    func_12E610(p);
    func_0D4200(0, (const char *)(func_12B448(0x1AB1)), 0, 0);
    func_0D4238(10);
}
