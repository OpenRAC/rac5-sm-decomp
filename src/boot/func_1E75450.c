/* Set the default four-float value for the particles_Ribbon translation unit. */
extern float D_01F67DF8[4];

void func_1E75450(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67DF8[0] = 0.0f;
        D_01F67DF8[3] = 1.0f;
        D_01F67DF8[2] = 0.0f;
        D_01F67DF8[1] = 0.0f;
    }
}
