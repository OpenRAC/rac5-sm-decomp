/* Set the default four-float value for the MCP_mcptrans_dream translation unit. */
extern float D_01F67D50[4];

void func_1E6E288(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67D50[0] = 0.0f;
        D_01F67D50[3] = 1.0f;
        D_01F67D50[2] = 0.0f;
        D_01F67D50[1] = 0.0f;
    }
}
