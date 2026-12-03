/* Set the default four-float value for the ENGINE_SndScream translation unit. */
extern float D_01FD1880[4];

void func_1E932D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01FD1880[0] = 0.0f;
        D_01FD1880[3] = 1.0f;
        D_01FD1880[2] = 0.0f;
        D_01FD1880[1] = 0.0f;
    }
}
