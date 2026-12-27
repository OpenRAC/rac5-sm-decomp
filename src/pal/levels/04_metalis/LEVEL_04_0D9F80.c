/* RAC5 role
 * Symbol: func_0D9F80
 * Name: DrawSelectionText
 * Kind: descriptive
 * Subsystem: Interface / Text
 * Confidence: medium
 * Behavior: Draws the selection captions and formats the selected item
 *   according to its kind.
 * Evidence: The switch reads D_003475B8 and func_0AEDA8 draws three scaled
 *   lines. The menu name is unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0DADA8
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

extern Panel D_003475B8;
extern char D_003475D8[];
extern Label D_00347680;
extern char D_0022DFD0[];
extern int D_0021DF3C;

extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0B3CF8(int a, unsigned int b, float c);
extern int func_0B3958(unsigned int id, Rect *out, float initial);
extern char *func_13E930(int id);
extern void func_0AEB10(short a, short b, char *c);
extern void func_0AEDA8(short a, short b, char *c, float sx, float sy);
extern void func_0B00F0(short a, short b, char *c);
extern void func_0AF9E0(short a, short b, char *c);
extern int func_0AD890(int *value);
extern void func_1405D8(int a, void *l, unsigned int c);
extern Entry *func_0242F0(int h, int k);
extern int func_0001A8(int value);
extern int func_000200(int value);
extern int func_0ADF90(char *dst, int id, char *s1, char *s2, char *s3);
extern int func_0BFBE8(void *p);
extern void func_0B0718(void *p);
extern void func_0B0750(void *p);
extern void func_0BFC40(void *value);

void func_0D9F80(void)
{
    Rect r;
    char buf[256];
    char *p;
    int obj;

    func_0B3CF8(0x2F, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x1D2, &r, 0.0f);
    func_0AEB10(r.x, r.h, func_13E930(0x1654));
    func_0B3958(0x1C5, &r, 0.0f);
    func_0B00F0(r.w, r.h, func_13E930(0x3F1));
    func_0B3958(0x1D0, &r, 0.0f);
    func_0AF9E0(func_0AD890((int *)&r), r.h, func_13E930(0x3E8));
    func_0B3958(0x1CB, &r, 0.0f);
    func_1405D8(0, &r, 0xFFFFFFFF);
    if (D_003475B8.shown != 0) {
        func_0B3958(0x1CB, &r, 0.0f);
        func_1405D8(1, &r, 0xFFFFFFFF);
    }
    switch (D_003475B8.kind) {
    case 1:
        sprintf(buf, func_13E930(0x3EC), D_003475B8.f10);
        break;
    case 4:
        sprintf(buf, func_13E930(0x3ED), func_13E930(func_0242F0(D_003475B8.f14, -1)->name));
        break;
    case 2:
        func_0ADF90(buf, 0x3EE, func_13E930(func_0001A8(D_003475B8.f14)), func_13E930(func_000200(D_003475B8.f14)), 0);
        break;
    }
    p = buf;
    func_0B3958(0x1CF, &r, 0.0f);
    func_0AEDA8(r.x, r.h, p, 0.9f, 0.9f);
    obj = func_0BFBE8(D_003475D8);
    if (obj != 0) {
        D_00347680.text = (int)func_13E930(D_003475B8.f4 + *(int *)(obj + 0xD0));
        if (D_0021DF3C != obj) {
            func_0B0718(&D_00347680);
            D_0021DF3C = obj;
        }
        func_0B0750(&D_00347680);
    }
    sprintf(p, D_0022DFD0, func_13E930(0x3EF), D_003475B8.f8);
    func_0B3958(0x1CE, &r, 0.0f);
    func_0AEDA8(r.x, r.h, p, 0.9f, 0.9f);
    func_0B3958(0x1CA, &r, 0.0f);
    func_0AEDA8(r.x, r.h, func_13E930(D_003475B8.f0), 0.9f, 0.9f);
    func_0BFC40(D_003475D8);
}
