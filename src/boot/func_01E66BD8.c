extern int MCP_GetState__Fv(void);
extern void func_01E66CB8(void);
extern int ReleaseBufferCache__Fv(void);
extern unsigned char g_McpGlobals[];

void func_01E66BD8(void)
{
    int state = MCP_GetState__Fv();

    switch (state) {
    case 0:
    case 1:
        break;
    case 2:
        func_01E66CB8();
        break;
    case 3:
        func_01E66CB8();
        ReleaseBufferCache__Fv();
        *(int *)(g_McpGlobals + 0x18) = state;
        break;
    }
}
