/* RAC5 role
 * Symbol: func_0D29B0
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0E1F10 receives two null
 *   options before func_0E1F48 requests level 10.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3738
 */
struct Obj;
extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int id);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);

void func_0D29B0(struct Obj *p)
{
    func_146BB0(p);
    func_0E1F10(0, (const char *)(func_1439E8(0x1AB1)), 0, 0);
    func_0E1F48(10);
}
