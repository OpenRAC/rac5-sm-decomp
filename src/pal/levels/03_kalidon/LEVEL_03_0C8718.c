/* RAC5 role
 * Symbol: func_0C8718
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_131AE8 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C94A0
 */
struct Obj;

extern char D_00346C10[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_133A40(struct Obj *p);
extern char *func_130878(int id);
extern int func_131AE8(void);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a);

void func_0C8718(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_133A40(p);
    buf = D_00346C10;
    fmt = func_130878(0x1AA0);
    a = func_131AE8();
    b = func_131AE8();
    sprintf(buf, fmt, a, b);
    func_0D6D38(2, buf, func_130878(0x1649), 0);
    func_0D6D70(5);
}
