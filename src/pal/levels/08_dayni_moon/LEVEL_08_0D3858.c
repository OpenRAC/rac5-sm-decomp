/* RAC5 role
 * Symbol: func_0D3858
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_144C58 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D45E0
 */
struct Obj;

extern char D_0037B010[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_146BB0(struct Obj *p);
extern char *func_1439E8(int id);
extern int func_144C58(void);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);

void func_0D3858(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_146BB0(p);
    buf = D_0037B010;
    fmt = func_1439E8(0x1AA0);
    a = func_144C58();
    b = func_144C58();
    sprintf(buf, fmt, a, b);
    func_0E1F10(2, buf, func_1439E8(0x1649), 0);
    func_0E1F48(5);
}
