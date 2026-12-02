typedef struct RenderContext RenderContext;

extern char D_002EA1F0[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_002EA1F0 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
