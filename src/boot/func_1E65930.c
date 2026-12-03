/* Set the default four-float value for the CORE_umd translation unit. */
extern float D_01F5F8A0[4];

void func_1E65930(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F5F8A0[0] = 0.0f;
        D_01F5F8A0[3] = 1.0f;
        D_01F5F8A0[2] = 0.0f;
        D_01F5F8A0[1] = 0.0f;
    }
}
