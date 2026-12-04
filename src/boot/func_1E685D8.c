/* Set the default four-float value for the MCP_mcpfont translation unit. */
extern float D_01F61B50[4];

void func_1E685D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F61B50[0] = 0.0f;
        D_01F61B50[3] = 1.0f;
        D_01F61B50[2] = 0.0f;
        D_01F61B50[1] = 0.0f;
    }
}
