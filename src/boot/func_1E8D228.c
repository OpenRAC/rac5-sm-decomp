/* Set the default four-float value for the SHARED_WAD_wadLoad translation unit. */
extern float D_01F7E658[4];

void func_1E8D228(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E658[0] = 0.0f;
        D_01F7E658[3] = 1.0f;
        D_01F7E658[2] = 0.0f;
        D_01F7E658[1] = 0.0f;
    }
}
