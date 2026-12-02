typedef struct RenderContext RenderContext;

extern char D_00287CF0[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_00287CF0 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
