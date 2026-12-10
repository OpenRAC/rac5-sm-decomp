/* USA LEVEL_05.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_141E78.c
   (LEVEL_01.REL 0x141E78), placed at 0x1809C0..+44. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x141E78 -- merges the shifted global value into the upper field of the packed word. */
extern unsigned int D_001F770C;
extern unsigned int D_00283C9C;

void func_141E78(void)
{
    D_001F770C = (D_001F770C & 0xF800FFFFU) | (D_00283C9C << 16);
}
