/* Set the default four-float value for the ENGINE_UTIL_PS2System translation unit. */
extern float D_01F77960[4];

void func_1E863A8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F77960[0] = 0.0f;
        D_01F77960[3] = 1.0f;
        D_01F77960[2] = 0.0f;
        D_01F77960[1] = 0.0f;
    }
}
