typedef struct RenderContext RenderContext;

typedef struct {
    char pad00[0x30];
    float first;
    char pad34[4];
    float third;
} Values;

extern unsigned int D_001EF418;
extern RenderContext *func_099328(unsigned int slot, int alternate);
extern unsigned int func_0171B8(void);
extern char *func_017268(unsigned int index);
