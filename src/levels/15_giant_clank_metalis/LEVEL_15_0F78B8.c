/* Captures the first word of the current back buffer for the Giant Clank renderer. */
typedef struct {
    int word0;
    int word4;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    char pad00[0x4408C];
    int back_buffer_word;
} RenderState;

extern RenderTarget gRT_BackBuffer;
extern RenderState D_002A8B58;

void func_0F78B8(void)
{
    D_002A8B58.back_buffer_word = gRT_BackBuffer.word0;
}
