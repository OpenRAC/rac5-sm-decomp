/* RAC5 role
 * Symbol: func_0B6AE0
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_10FA00 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B77D8
 */
struct Obj;

extern char D_0026AFD0[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_1112C0(struct Obj *p);
extern char *func_10E8A8(int id);
extern int func_10FA00(void);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);

void func_0B6AE0(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_1112C0(p);
    buf = D_0026AFD0;
    fmt = func_10E8A8(0x1AA0);
    a = func_10FA00();
    b = func_10FA00();
    sprintf(buf, fmt, a, b);
    func_0C5B88(2, buf, func_10E8A8(0x1649), 0);
    func_0C5BC0(5);
}
