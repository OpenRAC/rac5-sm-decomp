/* RAC5 role
 * Symbol: func_0CA990
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_136720 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB718
 */
struct Obj;

extern char D_00341690[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_138678(struct Obj *p);
extern char *func_1354B0(int id);
extern int func_136720(void);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);

void func_0CA990(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_138678(p);
    buf = D_00341690;
    fmt = func_1354B0(0x1AA0);
    a = func_136720();
    b = func_136720();
    sprintf(buf, fmt, a, b);
    func_0D8FB0(2, buf, func_1354B0(0x1649), 0);
    func_0D8FE8(5);
}
