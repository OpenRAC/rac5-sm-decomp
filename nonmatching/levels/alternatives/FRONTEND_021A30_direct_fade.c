/* USA FRONTEND.REL:0x021A30, 508-byte C alternative (6 December 2026); no matching credit.
 * Fades a marker entry toward its target and draws its highlight rectangle.
 * pinned profile, default assembler: 504/508 bytes, 22 differing words after a missing nop.
 * Reading the fade field directly in both the zero test and the multiply reproduces retail's float compare and copy (the retained form has 31 differing words). Retail has exactly one nop before the final div.s; the pinned profile emits none and every divpad profile emits two, so all later branch offsets shift by one word.
 * Reopen with a compiler or assembler route that pads the division with one nop, or a source order that moves one instruction between the multiply and the divide.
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

    if (m->fade != 0.0f) {
        x = (int)((unsigned int)rect[0] + (unsigned int)rect[2]) / 2;
        y = (int)((unsigned int)rect[3] + (unsigned int)rect[1]) / 2;
        f = (float)D_00027EA8;
        col = ((unsigned int)(int)(m->fade * 255.0f) << 24) | 0xFFFFFF;
        func_00ED40(0x30, (short)x, (short)y, col, col, col, col,
                    1.0f, 1.0f, f * 8.0f / 30.0f);
    }
    return ok;
}
