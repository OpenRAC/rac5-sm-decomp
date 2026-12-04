/* Set the default four-float value for the CORE_camera translation unit. */
extern float D_01F61BB0[4];

void func_1E68DD8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F61BB0[0] = 0.0f;
        D_01F61BB0[3] = 1.0f;
        D_01F61BB0[2] = 0.0f;
        D_01F61BB0[1] = 0.0f;
    }
}
