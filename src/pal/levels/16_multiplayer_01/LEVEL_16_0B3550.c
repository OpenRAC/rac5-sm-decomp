/* RAC5 role
 * Symbol: func_0B3550
 * Name: DrawSelectionDescription
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list headed by text 0x16F8 and updates the selected description.
 *   For entry -135, inserts a localized name when the extra lookup succeeds.
 * Evidence: func_024EA8 and func_0005D8 supply the record for sprintf. Without it the
 *   unformatted text from func_10F238 remains.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B4248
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
extern char D_00277200[];
extern char D_00277300[];
extern Label D_002772A8;
extern int D_001AE418;
extern void func_09D198(int a, unsigned int b, float f);
extern void func_09CDF8(int id, Rc *out, float f);
extern int func_096D10(Rc *r);
extern void func_098E80(short a, short b, int c);
extern int func_10F330(int a);
extern void func_0997E8(short a, short b, int c, float f, float g);
extern void func_098248(short a, short b, int c, float f, float g);
extern void func_097370(int a);
extern void func_0A94B0(void *a);
extern int func_0A9458(void *a);
extern int func_024EA8(int offset, unsigned char mask);
extern Rec *func_0005D8(int a);
extern char *func_10F238(int a);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_099BB8(Label *l);
extern void func_099BF0(Label *l);

void func_0B3550(void)
{
    Rc r;
    int s;
    Sel *sp;
    Rec *q;

    func_09D198(0x34, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x1FC, &r, 0.0f);
    func_098E80(func_096D10(&r), r.c, func_10F330(0x16F8));
    func_09CDF8(0x1FD, &r, 0.0f);
    func_0997E8(r.b, r.c, func_10F330(0x15FB), 0.75f, 0.75f);
    func_09CDF8(0x1F8, &r, 0.0f);
    func_098248(r.a, r.c, func_10F330(0x16FB), 0.75f, 0.75f);
    func_097370(0);
    func_0A94B0(D_00277200);
    func_097370(1);
    s = func_0A9458(D_00277200);
    sp = (Sel *)s;
    if (s == 0)
        return;
    if (sp->id == -0x87) {
        q = func_0005D8(func_024EA8(0xB6, 0xFF));
        if (q != 0) {
            sprintf(D_00277300, func_10F238(sp->id), func_10F330(q->first));
            D_002772A8.text = D_00277300;
        } else {
            D_002772A8.text = func_10F238(sp->id);
        }
    } else {
        D_002772A8.text = func_10F238(sp->id);
    }
    if (D_001AE418 != s) {
        func_099BB8(&D_002772A8);
        D_001AE418 = s;
    }
    func_099BF0(&D_002772A8);
}
