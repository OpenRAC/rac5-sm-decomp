/* RAC5 role
 * Symbol: func_11C198
 * Name: DrawAlternateResultsTable
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws up to four players' results with headings 0x1698 through 0x169A
 *   followed by the standard three statistics and summary.
 * Evidence: The first three values come from fields 0x34 through 0x3C in D_002E1290. The
 *   final three use the same fields as the compact table.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11D3D0
 */
typedef struct {
    short x;
    short pad_02;
    short y;
    short pad_06;
    short z;
    short pad_0A;
    short w;
    short pad_0E;
} Rect;

typedef struct {
    char pad_00[0xC];
    int v_0C;
    int v_10;
    int v_14;
    char pad_18[8];
    int v_20;
    int v_24;
    int v_28;
    char pad_2C[8];
    int v_34;
    int v_38;
    int v_3C;
    char name[0x20];
    char pad_60[0x60];
} Row;

extern Row D_002E1290[];
extern char D_002E1210[];
extern char D_001D0E88[];

extern void func_09C688(int id, Rect *out, float f);
extern Rect func_1198F8(int slot);
extern Rect func_1199F8(int slot, int row);
extern void func_09A4C0(int x0, int y0, int x1, int y1, float sx, float sy, unsigned c0, unsigned c1, unsigned c2,
                        unsigned c3, float z);
extern char *func_10F9D0(int id);
extern void func_097AD8(int x, int y, char *text, float sx, float sy);
extern int func_0965A0(Rect *r);
extern void func_098710(short a, short b, char *text);
extern void func_097840(int x, int y, char *text);
extern int sprintf(char *buf, const char *fmt, ...);

void func_11C198(void)
{
    Rect a;
    Rect b;
    Rect t;
    char buf[32];
    unsigned int i;

    func_09C688(0x238, &b, 0.0f);
    t = func_1198F8(1);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x1698), 1.0f, 1.0f);
    t = func_1198F8(2);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x1699), 1.0f, 1.0f);
    t = func_1198F8(3);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x169A), 1.0f, 1.0f);
    t = func_1198F8(4);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x168B), 1.0f, 1.0f);
    t = func_1198F8(5);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x168C), 1.0f, 1.0f);
    t = func_1198F8(6);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x168D), 1.0f, 1.0f);
    t = func_1198F8(7);
    a = t;
    func_09A4C0(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097AD8(a.x, a.w, func_10F9D0(0x168E), 1.0f, 1.0f);
    for (i = 0; i < 4; i++) {
        if (D_002E1290[i].name[0] != 0) {
            t = func_1199F8(0, i);
            a = t;
            func_098710(func_0965A0(&a), a.w, D_002E1290[i].name);
            sprintf(buf, D_001D0E88, D_002E1290[i].v_34);
            t = func_1199F8(1, i);
            a = t;
            func_097840(a.x, a.w, buf);
            sprintf(buf, D_001D0E88, D_002E1290[i].v_38);
            t = func_1199F8(2, i);
            a = t;
            func_097840(a.x, a.w, buf);
            sprintf(buf, D_001D0E88, D_002E1290[i].v_3C);
            t = func_1199F8(3, i);
            a = t;
            func_097840(a.x, a.w, buf);
            sprintf(buf, D_001D0E88, D_002E1290[i].v_0C);
            t = func_1199F8(4, i);
            a = t;
            func_097840(a.x, a.w, buf);
            sprintf(buf, D_001D0E88, D_002E1290[i].v_10);
            t = func_1199F8(5, i);
            a = t;
            func_097840(a.x, a.w, buf);
            sprintf(buf, D_001D0E88, D_002E1290[i].v_14);
            t = func_1199F8(6, i);
            a = t;
            func_097840(a.x, a.w, buf);
        }
    }
    t = func_1199F8(7, 0);
    a = t;
    func_097840(a.x, a.w, D_002E1210);
}
