/* RAC5 role
 * Symbol: func_0C9D70
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_1315A0 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CAAF8
 */
struct Obj;

extern char D_00335190[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_1334F8(struct Obj *p);
extern char *func_130310(int id);
extern int func_1315A0(void);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);

void func_0C9D70(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_1334F8(p);
    buf = D_00335190;
    fmt = func_130310(0x1AA0);
    a = func_1315A0();
    b = func_1315A0();
    sprintf(buf, fmt, a, b);
    func_0D8390(2, buf, func_130310(0x1649), 0);
    func_0D83C8(5);
}
