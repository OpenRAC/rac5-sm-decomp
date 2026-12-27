/* RAC5 role
 * Symbol: func_11A208
 * Name: DrawExtendedResultsTable
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Adds three statistics headed 0x16B2 through 0x16B4 ahead of the compact
 *   results for each named player.
 * Evidence: func_118A00 places the extra values in rows 3, 1 and 2. Rows 4 through 6
 *   reuse the three fields shown by func_119CD0.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x11B440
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
    char pad_2C[0x14];
    char name[0x20];
    char pad_60[0x60];
} Row;

extern Row D_002D2410[];
extern char D_002D2390[];
extern char D_001C3108[];

extern void func_09C2F0(int id, Rect *out, float f);
extern Rect func_118900(int slot);
extern Rect func_118A00(int slot, int row);
extern void func_09A128(int x0, int y0, int x1, int y1, float sx, float sy, unsigned c0, unsigned c1, unsigned c2,
                        unsigned c3, float z);
extern char *func_10E8A8(int id);
extern void func_097740(int x, int y, char *text, float sx, float sy);
extern int func_096208(Rect *r);
extern void func_098378(short a, short b, char *text);
extern void func_0974A8(int x, int y, char *text);
extern int sprintf(char *buf, const char *fmt, ...);

void func_11A208(void)
{
    Rect a;
    Rect b;
    Rect t;
    char buf[32];
    unsigned int i;

    func_09C2F0(0x238, &b, 0.0f);
    t = func_118900(4);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x168B), 1.0f, 1.0f);
    t = func_118900(5);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x168C), 1.0f, 1.0f);
    t = func_118900(6);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x168D), 1.0f, 1.0f);
    t = func_118900(3);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x16B4), 1.0f, 1.0f);
    t = func_118900(1);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x16B2), 1.0f, 1.0f);
    t = func_118900(2);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x16B3), 1.0f, 1.0f);
    t = func_118900(7);
    a = t;
    func_09A128(b.x, a.y, b.z, a.w, 1.0f, 1.0f, 0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f);
    func_097740(a.x, a.w, func_10E8A8(0x168E), 1.0f, 1.0f);
    for (i = 0; i < 4; i++) {
        if (D_002D2410[i].name[0] != 0) {
            t = func_118A00(0, i);
            a = t;
            func_098378(func_096208(&a), a.w, D_002D2410[i].name);
            sprintf(buf, D_001C3108, D_002D2410[i].v_0C);
            t = func_118A00(4, i);
            a = t;
            func_0974A8(a.x, a.w, buf);
            sprintf(buf, D_001C3108, D_002D2410[i].v_10);
            t = func_118A00(5, i);
            a = t;
            func_0974A8(a.x, a.w, buf);
            sprintf(buf, D_001C3108, D_002D2410[i].v_14);
            t = func_118A00(6, i);
            a = t;
            func_0974A8(a.x, a.w, buf);
            sprintf(buf, D_001C3108, D_002D2410[i].v_20);
            t = func_118A00(3, i);
            a = t;
            func_0974A8(a.x, a.w, buf);
            sprintf(buf, D_001C3108, D_002D2410[i].v_24);
            t = func_118A00(1, i);
            a = t;
            func_0974A8(a.x, a.w, buf);
            sprintf(buf, D_001C3108, D_002D2410[i].v_28);
            t = func_118A00(2, i);
            a = t;
            func_0974A8(a.x, a.w, buf);
        }
    }
    t = func_118A00(7, 0);
    a = t;
    func_0974A8(a.x, a.w, D_002D2390);
}
