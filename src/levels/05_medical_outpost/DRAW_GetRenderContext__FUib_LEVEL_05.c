typedef struct RenderContext RenderContext;

extern char D_00286E30[];

RenderContext *DRAW_GetRenderContext__FUib(unsigned int slot, int alternate)
{
    char *contexts = D_00286E30 + slot * 0x170c;
    return (RenderContext *)(contexts + alternate * 0xe4);
}
