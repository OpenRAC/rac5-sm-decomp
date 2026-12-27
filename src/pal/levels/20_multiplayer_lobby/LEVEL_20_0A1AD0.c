/* RAC5 role
 * Symbol: func_0A1AD0
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_0E3270 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2758
 */
struct Obj;

extern char D_0019D510[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0E4B30(struct Obj *p);
extern char *func_0E2118(int id);
extern int func_0E3270(void);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);

void func_0A1AD0(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_0E4B30(p);
    buf = D_0019D510;
    fmt = func_0E2118(0x1AA0);
    a = func_0E3270();
    b = func_0E3270();
    sprintf(buf, fmt, a, b);
    func_0B0B78(2, buf, func_0E2118(0x1649), 0);
    func_0B0BB0(5);
}
