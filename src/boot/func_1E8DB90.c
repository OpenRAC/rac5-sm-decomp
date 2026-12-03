/* Set the default four-float value for the SHARED_tjzip translation unit. */
extern float D_01F7E668[4];

void func_1E8DB90(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E668[0] = 0.0f;
        D_01F7E668[3] = 1.0f;
        D_01F7E668[2] = 0.0f;
        D_01F7E668[1] = 0.0f;
    }
}
