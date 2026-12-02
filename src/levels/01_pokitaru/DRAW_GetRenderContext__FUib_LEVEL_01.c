typedef struct RenderContext RenderContext;

extern char D_0029AF70[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_0029AF70 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
