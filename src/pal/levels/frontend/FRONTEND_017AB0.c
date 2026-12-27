/* RAC5 role
 * Symbol: func_017AB0
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0140E0 receives two null
 *   options before func_014118 requests level 10.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018C28
 */
struct Obj;
extern void func_022938(struct Obj *p);
extern int func_01F778(int id);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a);

void func_017AB0(struct Obj *p)
{
    func_022938(p);
    func_0140E0(0, (const char *)(func_01F778(0x1AB1)), 0, 0);
    func_014118(10);
}
