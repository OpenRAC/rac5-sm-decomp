/* Set the default four-float value for the MCP_mcptrans_fall translation unit. */
extern float D_01F67CB8[4];

void func_1E6D818(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67CB8[0] = 0.0f;
        D_01F67CB8[3] = 1.0f;
        D_01F67CB8[2] = 0.0f;
        D_01F67CB8[1] = 0.0f;
    }
}
