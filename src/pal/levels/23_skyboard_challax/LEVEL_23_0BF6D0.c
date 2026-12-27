/* RAC5 role
 * Symbol: func_0BF6D0
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_124E98 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C03E8
 */
struct Obj;

extern char D_002FD1D0[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_126DF0(struct Obj *p);
extern char *func_123C28(int id);
extern int func_124E98(void);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);

void func_0BF6D0(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_126DF0(p);
    buf = D_002FD1D0;
    fmt = func_123C28(0x1AA0);
    a = func_124E98();
    b = func_124E98();
    sprintf(buf, fmt, a, b);
    func_0CDD80(2, buf, func_123C28(0x1649), 0);
    func_0CDDB8(5);
}
