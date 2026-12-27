/* RAC5 role
 * Symbol: func_0B6578
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_10F138 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7270
 */
struct Obj;

extern char D_0027A050[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_1109F8(struct Obj *p);
extern char *func_10DFE0(int id);
extern int func_10F138(void);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);

void func_0B6578(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_1109F8(p);
    buf = D_0027A050;
    fmt = func_10DFE0(0x1AA0);
    a = func_10F138();
    b = func_10F138();
    sprintf(buf, fmt, a, b);
    func_0C5620(2, buf, func_10DFE0(0x1649), 0);
    func_0C5658(5);
}
