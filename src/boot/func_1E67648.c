/* Set the default four-float value for the MCP_mcputil translation unit. */
extern float D_01F5FB40[4];

void func_1E67648(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F5FB40[0] = 0.0f;
        D_01F5FB40[3] = 1.0f;
        D_01F5FB40[2] = 0.0f;
        D_01F5FB40[1] = 0.0f;
    }
}
