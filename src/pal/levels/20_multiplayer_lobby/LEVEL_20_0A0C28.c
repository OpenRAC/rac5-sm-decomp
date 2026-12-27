/* RAC5 role
 * Symbol: func_0A0C28
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0B0B78 receives two null
 *   options before func_0B0BB0 requests level 10.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A18B0
 */
struct Obj;
extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);

void func_0A0C28(struct Obj *p)
{
    func_0E4B30(p);
    func_0B0B78(0, (const char *)(func_0E2118(0x1AB1)), 0, 0);
    func_0B0BB0(10);
}
