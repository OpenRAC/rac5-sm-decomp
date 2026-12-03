/* LEVEL_17:0x11DBB0 -- placement copy of LEVEL_16_11E188.c: resets a display state, sets a clear/window setup and runs two helpers. */

extern char D_002D2890[];

void func_09A128(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom,
                 unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
void func_11D6B8(int *text, int *icon_ids, int mode, int *alternate);
void func_09C690(int display_id, unsigned int color, float phase);
void func_0A89F0(char *a0);

void func_11DBB0(void *text, int display_id, int *icon_ids)
{
    func_09A128(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110,
                0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11D6B8(text, icon_ids, 1, 0);
    func_09C690(display_id, 0xFFFFFFFFu, 0.0f);
    func_0A89F0(D_002D2890);
}
