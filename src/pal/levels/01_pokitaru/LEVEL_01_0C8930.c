/* RAC5 role
 * Symbol: func_0C8930
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_133720 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C96B8
 */
struct Obj;

extern char D_0032BD90[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_135678(struct Obj *p);
extern char *func_1324B0(int id);
extern int func_133720(void);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);

void func_0C8930(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_135678(p);
    buf = D_0032BD90;
    fmt = func_1324B0(0x1AA0);
    a = func_133720();
    b = func_133720();
    sprintf(buf, fmt, a, b);
    func_0D6F50(2, buf, func_1324B0(0x1649), 0);
    func_0D6F88(5);
}
