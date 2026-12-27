/* RAC5 role
 * Symbol: func_0C9AE8
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0D8FB0 receives two null
 *   options before func_0D8FE8 requests level 10.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA870
 */
struct Obj;
extern void func_138678(struct Obj *p);
extern int func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);

void func_0C9AE8(struct Obj *p)
{
    func_138678(p);
    func_0D8FB0(0, (const char *)(func_1354B0(0x1AB1)), 0, 0);
    func_0D8FE8(10);
}
