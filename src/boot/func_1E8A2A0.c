/* Set the default four-float value for the ENGINE_animation translation unit. */
extern float D_01F7AA30[4];

void func_1E8A2A0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7AA30[0] = 0.0f;
        D_01F7AA30[3] = 1.0f;
        D_01F7AA30[2] = 0.0f;
        D_01F7AA30[1] = 0.0f;
    }
}
