/* Set the default four-float value for the SHARED_WAD_globalWad translation unit. */
extern float D_01FD1838[4];

void func_1E90A68(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01FD1838[0] = 0.0f;
        D_01FD1838[3] = 1.0f;
        D_01FD1838[2] = 0.0f;
        D_01FD1838[1] = 0.0f;
    }
}
