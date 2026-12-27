/* RAC5 role
 * Symbol: func_0CF240
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_139AD0 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CFFC8
 */
struct Obj;

extern char D_00343290[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_13BA28(struct Obj *p);
extern char *func_138860(int id);
extern int func_139AD0(void);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);

void func_0CF240(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_13BA28(p);
    buf = D_00343290;
    fmt = func_138860(0x1AA0);
    a = func_139AD0();
    b = func_139AD0();
    sprintf(buf, fmt, a, b);
    func_0DD8E0(2, buf, func_138860(0x1649), 0);
    func_0DD918(5);
}
