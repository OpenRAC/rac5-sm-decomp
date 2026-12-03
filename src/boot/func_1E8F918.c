/* Set the default four-float value for the LIBHIG_modulemgr translation unit. */
extern float D_01FBE740[4];

void func_1E8F918(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01FBE740[0] = 0.0f;
        D_01FBE740[3] = 1.0f;
        D_01FBE740[2] = 0.0f;
        D_01FBE740[1] = 0.0f;
    }
}
