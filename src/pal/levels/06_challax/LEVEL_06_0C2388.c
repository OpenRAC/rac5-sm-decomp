/* RAC5 role
 * Symbol: func_0C2388
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0D1850 receives two null
 *   options before func_0D1888 requests level 10.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3100
 */
struct Obj;
extern void func_12BD48(struct Obj *p);
extern int func_128B80(int id);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);

void func_0C2388(struct Obj *p)
{
    func_12BD48(p);
    func_0D1850(0, (const char *)(func_128B80(0x1AB1)), 0, 0);
    func_0D1888(10);
}
