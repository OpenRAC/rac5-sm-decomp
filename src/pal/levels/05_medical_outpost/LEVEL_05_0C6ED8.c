/* RAC5 role
 * Symbol: func_0C6ED8
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_12F098 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7C50
 */
struct Obj;

extern char D_00317C50[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_130FF0(struct Obj *p);
extern char *func_12DE28(int id);
extern int func_12F098(void);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);

void func_0C6ED8(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_130FF0(p);
    buf = D_00317C50;
    fmt = func_12DE28(0x1AA0);
    a = func_12F098();
    b = func_12F098();
    sprintf(buf, fmt, a, b);
    func_0D54F8(2, buf, func_12DE28(0x1649), 0);
    func_0D5530(5);
}
