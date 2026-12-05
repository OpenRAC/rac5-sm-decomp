/* LEVEL_06:0x19A638. Applies the selected table entry to the setup word. */
extern unsigned int D_001F7BC8;
extern unsigned int D_00284B40[];
extern unsigned int D_001F7BC4;

void func_19A638(void)
{
    unsigned int selected = D_00284B40[D_001F7BC8];

    D_001F7BC4 = (D_001F7BC4 & 0xf800ffffU) | (selected << 16);
}
