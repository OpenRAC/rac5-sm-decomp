/* RAC5 role
 * Symbol: func_0C3230
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_129DF0 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3FA8
 */
struct Obj;

extern char D_00318B10[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_12BD48(struct Obj *p);
extern char *func_128B80(int id);
extern int func_129DF0(void);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);

void func_0C3230(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_12BD48(p);
    buf = D_00318B10;
    fmt = func_128B80(0x1AA0);
    a = func_129DF0();
    b = func_129DF0();
    sprintf(buf, fmt, a, b);
    func_0D1850(2, buf, func_128B80(0x1649), 0);
    func_0D1888(5);
}
