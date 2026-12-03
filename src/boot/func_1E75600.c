/* Set the default four-float value for the particles_Spiral translation unit. */
extern float D_01F67E08[4];

void func_1E75600(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67E08[0] = 0.0f;
        D_01F67E08[3] = 1.0f;
        D_01F67E08[2] = 0.0f;
        D_01F67E08[1] = 0.0f;
    }
}
