/* RAC5 role
 * Symbol: func_0B75A0
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_110488 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8298
 */
struct Obj;

extern char D_00279CD0[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_111D48(struct Obj *p);
extern char *func_10F330(int id);
extern int func_110488(void);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);

void func_0B75A0(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_111D48(p);
    buf = D_00279CD0;
    fmt = func_10F330(0x1AA0);
    a = func_110488();
    b = func_110488();
    sprintf(buf, fmt, a, b);
    func_0C6648(2, buf, func_10F330(0x1649), 0);
    func_0C6680(5);
}
