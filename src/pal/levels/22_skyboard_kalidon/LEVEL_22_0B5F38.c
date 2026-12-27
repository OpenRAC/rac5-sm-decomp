/* RAC5 role
 * Symbol: func_0B5F38
 * Name: ShowCardCheckNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Reset the menu object and show the card check warning without buttons.
 * Evidence: Text 0x1AB1 warns against removing the card. func_0C5490 receives two null
 *   options before func_0C54C8 requests level 10.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6C50
 */
struct Obj;
extern void func_10CB48(struct Obj *p);
extern int func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);

void func_0B5F38(struct Obj *p)
{
    func_10CB48(p);
    func_0C5490(0, (const char *)(func_109980(0x1AB1)), 0, 0);
    func_0C54C8(10);
}
