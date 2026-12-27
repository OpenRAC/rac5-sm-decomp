/* RAC5 role
 * Symbol: func_0BE828
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0CDD80 receives two null
 *   options before func_0CDDB8 requests level 10.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF540
 */
struct Obj;
extern void func_126DF0(struct Obj *p);
extern int func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);

void func_0BE828(struct Obj *p)
{
    func_126DF0(p);
    func_0CDD80(0, (const char *)(func_123C28(0x1AB1)), 0, 0);
    func_0CDDB8(10);
}
