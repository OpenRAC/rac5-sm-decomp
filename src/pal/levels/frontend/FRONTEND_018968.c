/* RAC5 role
 * Symbol: func_018968
 * Name: ShowInsufficientSpacePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the required free space in KB and ask whether to continue without
 *   creating a save.
 * Evidence: sprintf inserts the result of func_0210B0 into 0x1AC4. func_0140E0 displays
 *   OK and Cancel (0x173C and 0x1649) at page level 5.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019AE0
 */
struct Obj;

extern char D_001973B8[];

extern void func_022938(struct Obj *p);
extern char *func_01F778(int id);
extern int func_0210B0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int mode);

void func_018968(struct Obj *p)
{
    char *buf;
    char *fmt;
    char *title;

    func_022938(p);
    buf = D_001973B8;
    fmt = func_01F778(0x1AC4);
    sprintf(buf, fmt, func_0210B0());
    title = func_01F778(0x173C);
    func_0140E0(3, buf, title, func_01F778(0x1649));
    func_014118(5);
}
