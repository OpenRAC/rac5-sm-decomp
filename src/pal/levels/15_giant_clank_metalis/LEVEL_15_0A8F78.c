/* RAC5 role
 * Symbol: func_0A8F78
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_0F25E8 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A9C50
 */
struct Obj;

extern char D_002435D0[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0F4540(struct Obj *p);
extern char *func_0F1378(int id);
extern int func_0F25E8(void);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);

void func_0A8F78(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_0F4540(p);
    buf = D_002435D0;
    fmt = func_0F1378(0x1AA0);
    a = func_0F25E8();
    b = func_0F25E8();
    sprintf(buf, fmt, a, b);
    func_0B7590(2, buf, func_0F1378(0x1649), 0);
    func_0B75C8(5);
}
