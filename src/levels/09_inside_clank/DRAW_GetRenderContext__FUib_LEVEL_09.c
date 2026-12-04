typedef struct RenderContext RenderContext;

extern char D_002826F0[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_002826F0 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
