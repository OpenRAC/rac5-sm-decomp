/* Set the default four-float value for the SYSTEMS_powerDownCbArray translation unit. */
extern float D_01F7E690[4];

void func_1E8DCC0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E690[0] = 0.0f;
        D_01F7E690[3] = 1.0f;
        D_01F7E690[2] = 0.0f;
        D_01F7E690[1] = 0.0f;
    }
}
