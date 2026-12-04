/* Set the default four-float value for the SYSTEMS_memcard_ps2 translation unit. */
extern float D_01F28100[4];

void func_1E64A38(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F28100[0] = 0.0f;
        D_01F28100[3] = 1.0f;
        D_01F28100[2] = 0.0f;
        D_01F28100[1] = 0.0f;
    }
}
