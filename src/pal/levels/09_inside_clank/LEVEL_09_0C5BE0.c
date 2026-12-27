/* RAC5 role
 * Symbol: func_0C5BE0
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_12C6B8 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6968
 */
struct Obj;

extern char D_00313510[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_12E610(struct Obj *p);
extern char *func_12B448(int id);
extern int func_12C6B8(void);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);

void func_0C5BE0(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_12E610(p);
    buf = D_00313510;
    fmt = func_12B448(0x1AA0);
    a = func_12C6B8();
    b = func_12C6B8();
    sprintf(buf, fmt, a, b);
    func_0D4200(2, buf, func_12B448(0x1649), 0);
    func_0D4238(5);
}
