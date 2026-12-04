/* USA FRONTEND.REL:0x00EA70, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 404/408 bytes, 77 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Recover the quadword save layout and signed-coordinate lifetimes. Verify ownership of the frontend tail and resolve both local helper bindings.
 * No matching credit.
 */
extern void func_007ED8(unsigned int texture);
extern void func_008E10(short x, short y, short width, short height,
                        unsigned int color, unsigned int mask, float u0,
                        float v0, float u1, float v1);

void func_00EA70(unsigned int texture, short x0, short y0, short x1, short y1,
                 unsigned short u0, unsigned short v0, unsigned short u1,
                 unsigned short v1, unsigned int color)
{
    int width;
    int height;

    func_007ED8(texture);
    width = x1 - x0;
    height = y1 - y0;
    if (width >= 481 || height >= 273) {
        func_008E10(x0, y0, width, y1 - y0, color, 0xffffff,
                    u0 + 0.5f, v0 + 0.5f, u1 + 0.5f, v1 + 0.5f);
    } else {
        func_008E10(x0, y0, width, height, color, 0xffffff,
                    u0 + 0.5f, v0 + 0.5f, u1 + 0.5f, v1 + 0.5f);
    }
}
