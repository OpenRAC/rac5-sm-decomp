/* Set the default four-float value for the mobys_ShrinkBeam_ShrinkBeam translation unit. */
extern float D_01F67E18[4];

void func_1E763F8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67E18[0] = 0.0f;
        D_01F67E18[3] = 1.0f;
        D_01F67E18[2] = 0.0f;
        D_01F67E18[1] = 0.0f;
    }
}
