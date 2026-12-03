/* LEVEL_18:0x11D240 -- placement copy of LEVEL_16_11E188.c: resets a display state, sets a clear/window setup and runs two helpers. */

extern char D_002E1910[];

void func_099C40(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom,
                 unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
void func_11CD48(int *text, int *icon_ids, int mode, int *alternate);
void func_09C1A8(int display_id, unsigned int color, float phase);
void func_0A8488(char *a0);

void func_11D240(void *text, int display_id, int *icon_ids)
{
    func_099C40(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110,
                0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11CD48(text, icon_ids, 1, 0);
    func_09C1A8(display_id, 0xFFFFFFFFu, 0.0f);
    func_0A8488(D_002E1910);
}
