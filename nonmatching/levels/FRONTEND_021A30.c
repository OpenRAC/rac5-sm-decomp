/* USA FRONTEND.REL [0x021A30, 0x021C2C).
 * Pinned GCC links 504 of 508 bytes.
 * The first differing word starts at +0x2C.
 * Recover the floating-point live ranges around the paired rectangle draws and their stack arguments.
 */
typedef struct {
    float fade;
    char pad04[0x824 - 4];
} Marker;

extern Marker D_001ECA04[];
extern unsigned int D_00027EA8;

extern int func_021A00(unsigned int id);
extern int func_021918(unsigned int id);
typedef struct {
    short x0, pad02;
    short y0, pad06;
    short x1, pad0A;
    short y1;
} MarkerRectHalves;

extern void func_00ECC0(void *entry, MarkerRectHalves *rect, int arg);
extern void func_00ED40(int sprite, short x, short y, int c0, int c1, int c2, int c3,
                         float one, float two, float scale);

int func_021A30(unsigned int id, int *rect, int arg)
{
    Marker *m;
    int ok;
    int x;
    int y;
    int col;
    float fade;
    float f;

    if (rect == 0) {
        return 0;
    }
    m = &D_001ECA04[id];
    ok = 1;
    if (func_021A00(id) == 6) {
        m->fade = m->fade + 0.083333336f;
        if (1.0f < m->fade) {
            m->fade = 1.0f;
        }
    } else {
        m->fade = m->fade - 0.083333336f;
        if (m->fade < 0.0f) {
            m->fade = 0.0f;
        }
    }
    if (func_021A00(id) != 5) {
        ok = 0;
    }
    if (!(id < 7)) {
        ok = 0;
    }
    if (ok != 0) {
        func_00ECC0((void *)func_021918(id), (MarkerRectHalves *)rect, arg);
    }
    fade = m->fade;
    if (fade != 0.0f) {
        x = (int)((unsigned int)rect[0] + (unsigned int)rect[2]) / 2;
        y = (int)((unsigned int)rect[3] + (unsigned int)rect[1]) / 2;
        f = (float)D_00027EA8;
        col = ((unsigned int)(int)(fade * 255.0f) << 24) | 0xFFFFFF;
        func_00ED40(0x30, (short)x, (short)y, col, col, col, col,
                    1.0f, 1.0f, f * 8.0f / 30.0f);
    }
    return ok;
}
