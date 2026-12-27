/* RAC5 role
 * Symbol: func_0B2E28
 * Name: DrawSelectionDescription
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws the list headed by text 0x16F8 and updates the selected description.
 *   For entry -135, inserts a localized name when the extra lookup succeeds.
 * Evidence: func_024A50 and func_0005D8 supply the record for sprintf. Without it the
 *   unformatted text from func_10F8D8 remains.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B3B20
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
extern char D_00277380[];
extern char D_00277480[];
extern Label D_00277428;
extern int D_001AF598;
extern void func_09CA28(int a, unsigned int b, float f);
extern void func_09C688(int id, Rc *out, float f);
extern int func_0965A0(Rc *r);
extern void func_098710(short a, short b, int c);
extern int func_10F9D0(int a);
extern void func_099078(short a, short b, int c, float f, float g);
extern void func_097AD8(short a, short b, int c, float f, float g);
extern void func_096C00(int a);
extern void func_0A8D88(void *a);
extern int func_0A8D30(void *a);
extern int func_024A50(int offset, unsigned char mask);
extern Rec *func_0005D8(int a);
extern char *func_10F8D8(int a);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_099448(Label *l);
extern void func_099480(Label *l);

void func_0B2E28(void)
{
    Rc r;
    int s;
    Sel *sp;
    Rec *q;

    func_09CA28(0x34, 0xFFFFFFFF, 0.0f);
    func_09C688(0x1FC, &r, 0.0f);
    func_098710(func_0965A0(&r), r.c, func_10F9D0(0x16F8));
    func_09C688(0x1FD, &r, 0.0f);
    func_099078(r.b, r.c, func_10F9D0(0x15FB), 0.75f, 0.75f);
    func_09C688(0x1F8, &r, 0.0f);
    func_097AD8(r.a, r.c, func_10F9D0(0x16FB), 0.75f, 0.75f);
    func_096C00(0);
    func_0A8D88(D_00277380);
    func_096C00(1);
    s = func_0A8D30(D_00277380);
    sp = (Sel *)s;
    if (s == 0)
        return;
    if (sp->id == -0x87) {
        q = func_0005D8(func_024A50(0xB6, 0xFF));
        if (q != 0) {
            sprintf(D_00277480, func_10F8D8(sp->id), func_10F9D0(q->first));
            D_00277428.text = D_00277480;
        } else {
            D_00277428.text = func_10F8D8(sp->id);
        }
    } else {
        D_00277428.text = func_10F8D8(sp->id);
    }
    if (D_001AF598 != s) {
        func_099448(&D_00277428);
        D_001AF598 = s;
    }
    func_099480(&D_00277428);
}
