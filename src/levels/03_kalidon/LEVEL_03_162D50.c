/* LEVEL_03:0x162D50. Applies the setup field to the Drone01Light configuration word. */
extern unsigned int D_002B2C5C;
extern unsigned int D_0021FCE4;

void func_162D50(void)
{
    D_0021FCE4 = (D_0021FCE4 & 0xf800ffffU) | (D_002B2C5C << 16);
}
