/* Set the default four-float value for the ENGINE_draw translation unit. */
extern float D_01F67E40[4];

void func_1E7A200(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67E40[0] = 0.0f;
        D_01F67E40[3] = 1.0f;
        D_01F67E40[2] = 0.0f;
        D_01F67E40[1] = 0.0f;
    }
}
