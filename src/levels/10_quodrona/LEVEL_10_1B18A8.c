/* LEVEL_10:0x1B18A8. Applies the selected table entry to the setup word. */
extern unsigned int D_00211A60;
extern unsigned int D_002A11C0[];
extern unsigned int D_00211A5C;

void func_1B18A8(void)
{
    unsigned int selected = D_002A11C0[D_00211A60];

    D_00211A5C = (D_00211A5C & 0xf800ffffU) | (selected << 16);
}
