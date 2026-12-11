/* USA LEVEL_07.REL copy of the accepted boot source src/boot/DRAW_GetTextureSize__FPiT0i.c (boot 0x01E78F20),
   placed at 0x09B330..+164. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
extern int func_0A5CF0(int fmt);
extern int func_0A5D20(int fmt);

void DRAW_GetTextureSize__FPiT0i(int *w, int *h, int fmt) {
    switch (fmt) {
    case 0x7FE:
        *w = 0x200;
        *h = 0x1A0;
        break;
    case 0x7FD:
        *w = 0x80;
        *h = 0x40;
        break;
    case 0x7FC:
        *w = 1;
        *h = 1;
        break;
    default:
        *w = func_0A5CF0(fmt);
        *h = func_0A5D20(fmt);
        break;
    }
}
