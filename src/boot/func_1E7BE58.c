/* Set the default four-float value for the ENGINE_particle translation unit. */
extern float D_01F69B78[4];

void func_1E7BE58(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F69B78[0] = 0.0f;
        D_01F69B78[3] = 1.0f;
        D_01F69B78[2] = 0.0f;
        D_01F69B78[1] = 0.0f;
    }
}
