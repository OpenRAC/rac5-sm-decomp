/* RAC5 role
 * Symbol: func_0B6E78
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_110B28 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7B70
 */
struct Obj;

extern char D_00279E50[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_1123E8(struct Obj *p);
extern char *func_10F9D0(int id);
extern int func_110B28(void);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);

void func_0B6E78(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_1123E8(p);
    buf = D_00279E50;
    fmt = func_10F9D0(0x1AA0);
    a = func_110B28();
    b = func_110B28();
    sprintf(buf, fmt, a, b);
    func_0C5F20(2, buf, func_10F9D0(0x1649), 0);
    func_0C5F58(5);
}
