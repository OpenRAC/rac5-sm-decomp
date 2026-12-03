/* Set the default four-float value for the CORE_videoPlayer_App translation unit. */
extern float D_01FD3380[4];

void func_1E94448(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01FD3380[0] = 0.0f;
        D_01FD3380[3] = 1.0f;
        D_01FD3380[2] = 0.0f;
        D_01FD3380[1] = 0.0f;
    }
}
