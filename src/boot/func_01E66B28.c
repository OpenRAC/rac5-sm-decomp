/* Apply the original startup actions for each MCP state, including the buffer cache and the common brightness store. */
extern int MCP_GetState__Fv(void);
extern void func_01E66C50(int);
extern int AllocateBufferCache__FUi(unsigned int);
extern void func_01E67040(void);
extern int D_01EDDAB8;
extern int D_01EDDAD4;

void func_01E66B28(void)
{
    switch (MCP_GetState__Fv()) {
    case 2:
        func_01E66C50(0);
        D_01EDDAB8 = 1;
        D_01EDDAD4 = 255;
        break;
    case 3:
        AllocateBufferCache__FUi(0x200000);
        func_01E67040();
        D_01EDDAD4 = 0;
        break;
    case 1:
    case 4:
        D_01EDDAD4 = 255;
        break;
    }
}
