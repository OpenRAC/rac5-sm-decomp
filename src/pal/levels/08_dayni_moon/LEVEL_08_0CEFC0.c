/* RAC5 role
 * Symbol: func_0CEFC0
 * Name: DrawSelectionDescription
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list headed by text 0x16F8 and updates the selected description.
 *   For entry -135, inserts a localized name when the extra lookup succeeds.
 * Evidence: func_027A30 and func_0008D0 supply the record for sprintf. Without it the
 *   unformatted text from func_1438F0 remains.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0CFD20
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
extern char D_00378540[];
extern char D_00378640[];
extern Label D_003785E8;
extern int D_00249260;
extern void func_0B93E0(int a, unsigned int b, float f);
extern void func_0B9040(int id, Rc *out, float f);
extern int func_0B2F78(Rc *r);
extern void func_0B50C8(short a, short b, int c);
extern int func_1439E8(int a);
extern void func_0B5A30(short a, short b, int c, float f, float g);
extern void func_0B4490(short a, short b, int c, float f, float g);
extern void func_0B35E8(int a);
extern void func_0C5350(void *a);
extern int func_0C52F8(void *a);
extern int func_027A30(int offset, unsigned char mask);
extern Rec *func_0008D0(int a);
extern char *func_1438F0(int a);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0B5E00(Label *l);
extern void func_0B5E38(Label *l);

void func_0CEFC0(void)
{
    Rc r;
    int s;
    Sel *sp;
    Rec *q;

    func_0B93E0(0x34, 0xFFFFFFFF, 0.0f);
    func_0B9040(0x1FC, &r, 0.0f);
    func_0B50C8(func_0B2F78(&r), r.c, func_1439E8(0x16F8));
    func_0B9040(0x1FD, &r, 0.0f);
    func_0B5A30(r.b, r.c, func_1439E8(0x15FB), 0.75f, 0.75f);
    func_0B9040(0x1F8, &r, 0.0f);
    func_0B4490(r.a, r.c, func_1439E8(0x16FB), 0.75f, 0.75f);
    func_0B35E8(0);
    func_0C5350(D_00378540);
    func_0B35E8(1);
    s = func_0C52F8(D_00378540);
    sp = (Sel *)s;
    if (s == 0)
        return;
    if (sp->id == -0x87) {
        q = func_0008D0(func_027A30(0xB6, 0xFF));
        if (q != 0) {
            sprintf(D_00378640, func_1438F0(sp->id), func_1439E8(q->first));
            D_003785E8.text = D_00378640;
        } else {
            D_003785E8.text = func_1438F0(sp->id);
        }
    } else {
        D_003785E8.text = func_1438F0(sp->id);
    }
    if (D_00249260 != s) {
        func_0B5E00(&D_003785E8);
        D_00249260 = s;
    }
    func_0B5E38(&D_003785E8);
}
