/* RAC5 role
 * Symbol: func_0C2DA8
 * Name: DrawSelectionText
 * Kind: descriptive
 * Subsystem: Interface / Text
 * Confidence: medium
 * Behavior: Draws the selection captions and formats the selected item
 *   according to its kind.
 * Evidence: The switch reads D_0027B1B8 and func_097258 draws three scaled
 *   lines. The menu name is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0C3B40
 */

typedef struct {
    short x;
    char pad2[6];
    unsigned short w;
    char padA[2];
    unsigned short h;
    char padE[2];
} Rect;

typedef struct {
    int f0;
    int f4;
    int f8;
    int kind;
    int f10;
    int f14;
    char pad18[4];
    unsigned char shown;
} Panel;

typedef struct {
    char pad0[0x14];
    int text;
} Label;

typedef struct {
    char pad0[0x10];
    int name;
} Entry;

extern Panel D_0027B1B8;
extern char D_0027B1D8[];
extern Label D_0027B280;
extern char D_001CAA90[];
extern int D_001B3DAC;

extern int sprintf(char *buf, const char *fmt, ...);
extern void func_09C1A8(int a, unsigned int b, float c);
extern int func_09BE08(unsigned int id, Rect *out, float initial);
extern char *func_10DFE0(int id);
extern void func_096FC0(short a, short b, char *c);
extern void func_097258(short a, short b, char *c, float sx, float sy);
extern void func_0985A0(short a, short b, char *c);
extern void func_097E90(short a, short b, char *c);
extern int func_095D20(int *value);
extern void func_10FB78(int a, void *l, unsigned int c);
extern Entry *func_021758(int h, int k);
extern int func_0001A8(int value);
extern int func_000200(int value);
extern int func_096410(char *dst, int id, char *s1, char *s2, char *s3);
extern int func_0A8430(void *p);
extern void func_098BC8(void *p);
extern void func_098C00(void *p);
extern void func_0A8488(void *value);

void func_0C2DA8(void)
{
    Rect r;
    char buf[256];
    char *p;
    int obj;

    func_09C1A8(0x2F, 0xFFFFFFFF, 0.0f);
    func_09BE08(0x1D2, &r, 0.0f);
    func_096FC0(r.x, r.h, func_10DFE0(0x1654));
    func_09BE08(0x1C5, &r, 0.0f);
    func_0985A0(r.w, r.h, func_10DFE0(0x3F1));
    func_09BE08(0x1D0, &r, 0.0f);
    func_097E90(func_095D20((int *)&r), r.h, func_10DFE0(0x3E8));
    func_09BE08(0x1CB, &r, 0.0f);
    func_10FB78(0, &r, 0xFFFFFFFF);
    if (D_0027B1B8.shown != 0) {
        func_09BE08(0x1CB, &r, 0.0f);
        func_10FB78(1, &r, 0xFFFFFFFF);
    }
    switch (D_0027B1B8.kind) {
    case 1:
        sprintf(buf, func_10DFE0(0x3EC), D_0027B1B8.f10);
        break;
    case 4:
        sprintf(buf, func_10DFE0(0x3ED), func_10DFE0(func_021758(D_0027B1B8.f14, -1)->name));
        break;
    case 2:
        func_096410(buf, 0x3EE, func_10DFE0(func_0001A8(D_0027B1B8.f14)), func_10DFE0(func_000200(D_0027B1B8.f14)), 0);
        break;
    }
    p = buf;
    func_09BE08(0x1CF, &r, 0.0f);
    func_097258(r.x, r.h, p, 0.9f, 0.9f);
    obj = func_0A8430(D_0027B1D8);
    if (obj != 0) {
        D_0027B280.text = (int)func_10DFE0(D_0027B1B8.f4 + *(int *)(obj + 0xD0));
        if (D_001B3DAC != obj) {
            func_098BC8(&D_0027B280);
            D_001B3DAC = obj;
        }
        func_098C00(&D_0027B280);
    }
    sprintf(p, D_001CAA90, func_10DFE0(0x3EF), D_0027B1B8.f8);
    func_09BE08(0x1CE, &r, 0.0f);
    func_097258(r.x, r.h, p, 0.9f, 0.9f);
    func_09BE08(0x1CA, &r, 0.0f);
    func_097258(r.x, r.h, func_10DFE0(D_0027B1B8.f0), 0.9f, 0.9f);
    func_0A8488(D_0027B1D8);
}
