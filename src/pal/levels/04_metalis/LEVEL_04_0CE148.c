/* RAC5 role
 * Symbol: func_0CE148
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_13FBA0 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CEED0
 */
struct Obj;

extern char D_00346590[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_141AF8(struct Obj *p);
extern char *func_13E930(int id);
extern int func_13FBA0(void);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);

void func_0CE148(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_141AF8(p);
    buf = D_00346590;
    fmt = func_13E930(0x1AA0);
    a = func_13FBA0();
    b = func_13FBA0();
    sprintf(buf, fmt, a, b);
    func_0DC800(2, buf, func_13E930(0x1649), 0);
    func_0DC838(5);
}
