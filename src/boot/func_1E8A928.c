/* Set the default four-float value for the ENGINE_skinmesh translation unit. */
extern float D_01F7E2C0[4];

void func_1E8A928(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E2C0[0] = 0.0f;
        D_01F7E2C0[3] = 1.0f;
        D_01F7E2C0[2] = 0.0f;
        D_01F7E2C0[1] = 0.0f;
    }
}
