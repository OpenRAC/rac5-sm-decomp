typedef struct RenderContext RenderContext;

extern char D_002B0870[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_002B0870 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
