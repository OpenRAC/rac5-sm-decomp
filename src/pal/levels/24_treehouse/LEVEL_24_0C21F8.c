/* RAC5 role
 * Symbol: func_0C21F8
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_129220 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2F20
 */
struct Obj;

extern char D_002F7C50[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_12B178(struct Obj *p);
extern char *func_127FB0(int id);
extern int func_129220(void);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);

void func_0C21F8(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_12B178(p);
    buf = D_002F7C50;
    fmt = func_127FB0(0x1AA0);
    a = func_129220();
    b = func_129220();
    sprintf(buf, fmt, a, b);
    func_0D08A8(2, buf, func_127FB0(0x1649), 0);
    func_0D08E0(5);
}
