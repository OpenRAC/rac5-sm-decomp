/* LEVEL_16:0x0A4D10 retained candidate.
 * The pinned compiler links 832 of 828 bytes in LEVEL_16. The first
 * difference is at +0x08. The second clamp call retains its import name
 * and moves from +0x18C to +0x188. Revisit the texture-coordinate
 * lifetimes and the short loop before verifying both call sites.
 */
extern unsigned int D_001AA744, D_001AA748;
extern unsigned int D_001AA758[], D_001AA768[];
extern float D_001AA760[];
extern char db_dlist[];

extern void func_097540(int mode, const float *center);
extern unsigned int TEXMGR_GetWidth__FUi(int index) __asm__("func_092E60");
extern unsigned int TEXMGR_GetHeight__FUi(int index) __asm__("func_092E90");
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern void func_09B618(unsigned int texture, short left, short top, short right,
                        short bottom, unsigned short u0, unsigned short v0,
                        unsigned short u1, unsigned short v1, unsigned int color);
extern void func_09B838(unsigned int texture, short left, short top, short right,
                        short bottom, unsigned int color);
extern void func_09ABA0(short left, short top, short right, short bottom,
                        unsigned int color);

void func_0A4D10(int player)
{
    int offset = 8;
    unsigned int color;

    func_097540(player, 0);
    if (player == 0)
        offset = -8;

    if (D_001AA744 != (unsigned int)-1) {
        void *list = *(void **)(db_dlist + 0x54);
        unsigned short u, v;
        short top = offset - 8;
        short middle = offset + 0x90;
        short bottom = offset + 0x118;

        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        u = TEXMGR_GetWidth__FUi(D_001AA744) - 1;
        v = TEXMGR_GetHeight__FUi(D_001AA744) - 1;
        color = (D_001AA758[player] << 24) | 0xFFFFFF;
        func_09B618(D_001AA744, -0x20, top, 0x40, middle, 1, 0, u, v, color);
        func_09B618(D_001AA744, -0x20, middle, 0x40, bottom, 1, v, u, 0, color);
        func_09B618(D_001AA744, 0x1A0, top, 0x200, middle, u, 0, 1, v, color);
        func_09B618(D_001AA744, 0x1A0, middle, 0x200, bottom, u, v, 1, 0, color);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    }

    if (D_001AA748 != (unsigned int)-1) {
        unsigned int alpha = D_001AA758[player];
        int count = (int)(D_001AA760[player] * 7.0f + 1.0f);
        short top = 200;
        short bottom = 216;

        for (; count > 0; --count, top -= 20, bottom -= 20)
            func_09B838(D_001AA748, 0x1B8, top, 0x1D8, bottom, (alpha << 24) | 0xFFFFFF);
    }

    color = (D_001AA768[player] & 0xFFFFFF) | (D_001AA758[player] << 24);
    func_09ABA0(0xEF, offset + 0x28, 0xF1, offset + 0x68, color);
    func_09ABA0(0xEF, offset + 0xA8, 0xF1, offset + 0xE8, color);
    func_09ABA0(0x90, offset + 0x87, 0xD0, offset + 0x89, color);
    func_09ABA0(0x110, offset + 0x87, 0x150, offset + 0x89, color);
}
