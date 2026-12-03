/* Set the default four-float value for the SHARED_WAD_loadCharacter translation unit. */
extern float D_01F7E6B0[4];

void func_1E8E808(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E6B0[0] = 0.0f;
        D_01F7E6B0[3] = 1.0f;
        D_01F7E6B0[2] = 0.0f;
        D_01F7E6B0[1] = 0.0f;
    }
}
