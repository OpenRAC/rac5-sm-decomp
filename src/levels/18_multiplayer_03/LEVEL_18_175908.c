/* USA LEVEL_18.REL copy of the accepted LEVEL_06.REL source src/levels/06_challax/LEVEL_06_19A638.c
   (LEVEL_06.REL 0x19A638), placed at 0x175908..+64. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_06:0x19A638. Applies the selected table entry to the setup word. */
extern unsigned int D_001BF848;
extern unsigned int D_0024E5C0[];
extern unsigned int D_001BF844;

void func_19A638(void)
{
    unsigned int selected = D_0024E5C0[D_001BF848];

    D_001BF844 = (D_001BF844 & 0xf800ffffU) | (selected << 16);
}
