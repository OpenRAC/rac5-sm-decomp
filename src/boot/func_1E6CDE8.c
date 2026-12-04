/* Set the default four-float value for the MCP_mcptrans_shrink translation unit. */
extern float D_01F67BB0[4];

void func_1E6CDE8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67BB0[0] = 0.0f;
        D_01F67BB0[3] = 1.0f;
        D_01F67BB0[2] = 0.0f;
        D_01F67BB0[1] = 0.0f;
    }
}
