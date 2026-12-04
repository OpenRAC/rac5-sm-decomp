/* Set the default four-float value for the ENGINE_light translation unit. */
extern float D_01F793C0[4];

void func_1E88A18(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F793C0[0] = 0.0f;
        D_01F793C0[3] = 1.0f;
        D_01F793C0[2] = 0.0f;
        D_01F793C0[1] = 0.0f;
    }
}
