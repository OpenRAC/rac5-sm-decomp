/* Set the default four-float value for the SHARED_Math_quat translation unit. */
extern float D_01F67E28[4];

void func_1E77FB8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67E28[0] = 0.0f;
        D_01F67E28[3] = 1.0f;
        D_01F67E28[2] = 0.0f;
        D_01F67E28[1] = 0.0f;
    }
}
