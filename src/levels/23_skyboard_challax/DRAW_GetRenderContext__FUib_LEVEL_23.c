typedef struct RenderContext RenderContext;

extern char D_0026C3B0[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_0026C3B0 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
