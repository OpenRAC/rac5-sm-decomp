extern int gMcpState;
extern int mcp_state;
extern void func_01E66BD8(void);
extern void func_01E66B28(void);

void func_01E66AC8(void)
{
    if (mcp_state != 0) {
        if (mcp_state == gMcpState) {
            mcp_state = 0;
        } else {
            func_01E66BD8();
            gMcpState = mcp_state;
            mcp_state = 0;
            func_01E66B28();
        }
    }
}
