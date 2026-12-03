/* LEVEL_20:0x0F0288 -- placement copy of LEVEL_16_11E188.c: resets a display state, sets a clear/window setup and runs two helpers. */

extern char D_00204AE8[];

void func_085328(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom,
                 unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
void func_0EFD90(int *text, int *icon_ids, int mode, int *alternate);
void func_087890(int display_id, unsigned int color, float phase);
void func_0939E0(char *a0);

void func_0F0288(void *text, int display_id, int *icon_ids)
{
    func_085328(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110,
                0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_0EFD90(text, icon_ids, 1, 0);
    func_087890(display_id, 0xFFFFFFFFu, 0.0f);
    func_0939E0(D_00204AE8);
}
