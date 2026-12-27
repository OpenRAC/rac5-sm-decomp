/* RAC5 role
 * Symbol: func_0C3DD0
 * Name: DrawSelectionText
 * Kind: descriptive
 * Subsystem: Interface / Text
 * Confidence: medium
 * Behavior: Draws the selection captions and formats the selected item
 *   according to its kind.
 * Evidence: The switch reads D_0027AE38 and func_098248 draws three scaled
 *   lines. The menu name is unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C4B68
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

extern Panel D_0027AE38;
extern char D_0027AE58[];
extern Label D_0027AF00;
extern char D_001C9510[];
extern int D_001B292C;

extern int sprintf(char *buf, const char *fmt, ...);
extern void func_09D198(int a, unsigned int b, float c);
extern int func_09CDF8(unsigned int id, Rect *out, float initial);
extern char *func_10F330(int id);
extern void func_097FB0(short a, short b, char *c);
extern void func_098248(short a, short b, char *c, float sx, float sy);
extern void func_099590(short a, short b, char *c);
extern void func_098E80(short a, short b, char *c);
extern int func_096D10(int *value);
extern void func_110EC8(int a, void *l, unsigned int c);
extern Entry *func_022110(int h, int k);
extern int func_0001A8(int value);
extern int func_000200(int value);
extern int func_097400(char *dst, int id, char *s1, char *s2, char *s3);
extern int func_0A9458(void *p);
extern void func_099BB8(void *p);
extern void func_099BF0(void *p);
extern void func_0A94B0(void *value);

void func_0C3DD0(void)
{
    Rect r;
    char buf[256];
    char *p;
    int obj;

    func_09D198(0x2F, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x1D2, &r, 0.0f);
    func_097FB0(r.x, r.h, func_10F330(0x1654));
    func_09CDF8(0x1C5, &r, 0.0f);
    func_099590(r.w, r.h, func_10F330(0x3F1));
    func_09CDF8(0x1D0, &r, 0.0f);
    func_098E80(func_096D10((int *)&r), r.h, func_10F330(0x3E8));
    func_09CDF8(0x1CB, &r, 0.0f);
    func_110EC8(0, &r, 0xFFFFFFFF);
    if (D_0027AE38.shown != 0) {
        func_09CDF8(0x1CB, &r, 0.0f);
        func_110EC8(1, &r, 0xFFFFFFFF);
    }
    switch (D_0027AE38.kind) {
    case 1:
        sprintf(buf, func_10F330(0x3EC), D_0027AE38.f10);
        break;
    case 4:
        sprintf(buf, func_10F330(0x3ED), func_10F330(func_022110(D_0027AE38.f14, -1)->name));
        break;
    case 2:
        func_097400(buf, 0x3EE, func_10F330(func_0001A8(D_0027AE38.f14)), func_10F330(func_000200(D_0027AE38.f14)), 0);
        break;
    }
    p = buf;
    func_09CDF8(0x1CF, &r, 0.0f);
    func_098248(r.x, r.h, p, 0.9f, 0.9f);
    obj = func_0A9458(D_0027AE58);
    if (obj != 0) {
        D_0027AF00.text = (int)func_10F330(D_0027AE38.f4 + *(int *)(obj + 0xD0));
        if (D_001B292C != obj) {
            func_099BB8(&D_0027AF00);
            D_001B292C = obj;
        }
        func_099BF0(&D_0027AF00);
    }
    sprintf(p, D_001C9510, func_10F330(0x3EF), D_0027AE38.f8);
    func_09CDF8(0x1CE, &r, 0.0f);
    func_098248(r.x, r.h, p, 0.9f, 0.9f);
    func_09CDF8(0x1CA, &r, 0.0f);
    func_098248(r.x, r.h, func_10F330(D_0027AE38.f0), 0.9f, 0.9f);
    func_0A94B0(D_0027AE58);
}
