/* Set the default four-float value for the HUD_hudQueuedPrompter translation unit. */
extern float D_01F7E3E0[4];

void func_1E8B108(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E3E0[0] = 0.0f;
        D_01F7E3E0[3] = 1.0f;
        D_01F7E3E0[2] = 0.0f;
        D_01F7E3E0[1] = 0.0f;
    }
}
