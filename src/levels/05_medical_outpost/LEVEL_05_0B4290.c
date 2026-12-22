/* RAC5 role
 * Symbol: func_0B4290
 * Name: DrawScopeOverlay
 * Kind: inferred
 * Subsystem: Hud / Scope
 * Confidence: medium
 * Behavior: Draws the full screen overlay of a view with the given index. It
 *   draws a frame from one texture in four mirrored quarters with clamped
 *   texture coordinates, then a column of 1 to 8 marks from a second texture,
 *   whose count follows a value between 0 and 1, and last four thin bars
 *   around the screen center. The opacity comes from a table per view and the
 *   bar color from another. A texture handle of 0xFFFFFFFF skips its part.
 * Evidence: func_0AB4E8 and func_0AB708 draw a textured rectangle with and
 *   without coordinates, func_0AAA70 draws a filled one, and the display list
 *   function sets the texture clamp mode. That the overlay belongs to a weapon
 *   scope and that the marks show the zoom level are inferred from the layout.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B4290; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B4290 */
struct DisplayList;

struct DisplayListDoubleBuffer {
    char pad_00[0x54];
    struct DisplayList *current;
};

extern struct DisplayListDoubleBuffer db_dlist;
extern unsigned int D_001EBA44;
extern unsigned int D_001EBA48;
extern int D_001EBA58[];
extern float D_001EBA60[];
extern int D_001EBA68[];

extern void func_0A7440(int mode, float *offsets);
extern int func_0A22B0(unsigned int texture);
extern int func_0A22E0(unsigned int texture);
extern void func_0AB4E8(unsigned int texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_0AB708(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0AAA70(short x, short y, short right, short bottom, unsigned int color);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(struct DisplayList *list, unsigned long u, unsigned long v);

static __inline__ void DrawCross(unsigned int color)
{
    func_0AAA70(239, 40, 241, 104, color);
    func_0AAA70(239, 168, 241, 232, color);
    func_0AAA70(144, 135, 208, 137, color);
    func_0AAA70(272, 135, 336, 137, color);
}

void func_0B4290(int index)
{
    func_0A7440(index, 0);
    if (D_001EBA44 != 0xFFFFFFFF) {
        struct DisplayList *list = db_dlist.current;
        unsigned int color;
        int width;
        int height;
        unsigned short u;
        unsigned short v;

        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        width = func_0A22B0(D_001EBA44);
        height = func_0A22E0(D_001EBA44);
        color = (D_001EBA58[index] << 24) | 0xFFFFFF;
        u = width - 1;
        v = height - 1;
        func_0AB4E8(D_001EBA44, -32, -72, 64, 208, 1, 0, u, v, color);
        func_0AB4E8(D_001EBA44, -32, 208, 64, 344, 1, v, u, 0, color);
        func_0AB4E8(D_001EBA44, 416, -72, 512, 208, u, 0, 1, v, color);
        func_0AB4E8(D_001EBA44, 416, 208, 512, 344, u, v, 1, 0, color);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    }
    if (D_001EBA48 != 0xFFFFFFFF) {
        int count = (int)(D_001EBA60[index] * 7.0f + 1.0f);
        short y = 200;
        unsigned int color;
        int i;

        color = (D_001EBA58[index] << 24) | 0xFFFFFF;
        for (i = 0; i < count; i++) {
            func_0AB708(D_001EBA48, 440, y, 472, y + 16, color);
            y -= 20;
        }
    }
    DrawCross((D_001EBA68[index] & 0xFFFFFF) | (D_001EBA58[index] << 24));
}
