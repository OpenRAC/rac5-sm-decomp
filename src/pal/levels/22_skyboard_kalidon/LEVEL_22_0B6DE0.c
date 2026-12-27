/* RAC5 role
 * Symbol: func_0B6DE0
 * Name: ShowCardStatusMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Formats message 0x1AA0 with two copies of 340 and presents it with choice
 *   0x1649. Requests page level five.
 * Evidence: The corresponding USA helper func_10ABF0 returns 340 for both arguments to
 *   sprintf. The units are unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7AF8
 */
struct Obj;

extern char D_00281950[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_10CB48(struct Obj *p);
extern char *func_109980(int id);
extern int func_10ABF0(void);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);

void func_0B6DE0(struct Obj *p)
{
    char *buf;
    char *fmt;
    int a;
    int b;

    func_10CB48(p);
    buf = D_00281950;
    fmt = func_109980(0x1AA0);
    a = func_10ABF0();
    b = func_10ABF0();
    sprintf(buf, fmt, a, b);
    func_0C5490(2, buf, func_109980(0x1649), 0);
    func_0C54C8(5);
}
