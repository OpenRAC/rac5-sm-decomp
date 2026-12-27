/* RAC5 role
 * Symbol: func_0BD960
 * Name: DrawSelectionDescription
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list headed by text 0x16F8 and updates the selected description.
 *   For entry -135, inserts a localized name when the extra lookup succeeds.
 * Evidence: func_024D38 and func_0006D8 supply the record for sprintf. Without it the
 *   unformatted text from func_127EB8 remains.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BE660
 */
typedef struct {
    short a;
    char pad2[6];
    unsigned short b;
    char padA[2];
    unsigned short c;
    char padE[2];
} Rc;
typedef struct {
    char pad0[0xD0];
    int id;
} Sel;
typedef struct {
    int first;
} Rec;
typedef struct {
    char pad0[0x14];
    char *text;
} Label;
extern char D_002F5180[];
extern char D_002F5280[];
extern Label D_002F5228;
extern int D_001D1020;
extern void func_0A8320(int a, unsigned int b, float f);
extern void func_0A7F80(int id, Rc *out, float f);
extern int func_0A1EF8(Rc *r);
extern void func_0A4008(short a, short b, int c);
extern int func_127FB0(int a);
extern void func_0A4970(short a, short b, int c, float f, float g);
extern void func_0A33D0(short a, short b, int c, float f, float g);
extern void func_0A2528(int a);
extern void func_0B3CF0(void *a);
extern int func_0B3C98(void *a);
extern int func_024D38(int offset, unsigned char mask);
extern Rec *func_0006D8(int a);
extern char *func_127EB8(int a);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0A4D40(Label *l);
extern void func_0A4D78(Label *l);

void func_0BD960(void)
{
    Rc r;
    int s;
    Sel *sp;
    Rec *q;

    func_0A8320(0x34, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x1FC, &r, 0.0f);
    func_0A4008(func_0A1EF8(&r), r.c, func_127FB0(0x16F8));
    func_0A7F80(0x1FD, &r, 0.0f);
    func_0A4970(r.b, r.c, func_127FB0(0x15FB), 0.75f, 0.75f);
    func_0A7F80(0x1F8, &r, 0.0f);
    func_0A33D0(r.a, r.c, func_127FB0(0x16FB), 0.75f, 0.75f);
    func_0A2528(0);
    func_0B3CF0(D_002F5180);
    func_0A2528(1);
    s = func_0B3C98(D_002F5180);
    sp = (Sel *)s;
    if (s == 0)
        return;
    if (sp->id == -0x87) {
        q = func_0006D8(func_024D38(0xB6, 0xFF));
        if (q != 0) {
            sprintf(D_002F5280, func_127EB8(sp->id), func_127FB0(q->first));
            D_002F5228.text = D_002F5280;
        } else {
            D_002F5228.text = func_127EB8(sp->id);
        }
    } else {
        D_002F5228.text = func_127EB8(sp->id);
    }
    if (D_001D1020 != s) {
        func_0A4D40(&D_002F5228);
        D_001D1020 = s;
    }
    func_0A4D78(&D_002F5228);
}
