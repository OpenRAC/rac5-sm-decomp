/* LEVEL_16:0x11E188 -- resets a display state, sets a clear/window setup and runs two helpers. */

extern char D_002E1590[];

void func_09AC30(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom,
                 unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
void func_11DC90(int *text, int *icon_ids, int mode, int *alternate);
void func_09D198(int display_id, unsigned int color, float phase);
void func_0A94B0(char *a0);

void func_11E188(void *text, int display_id, int *icon_ids)
{
    func_09AC30(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110,
                0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11DC90(text, icon_ids, 1, 0);
    func_09D198(display_id, 0xFFFFFFFFu, 0.0f);
    func_0A94B0(D_002E1590);
}
