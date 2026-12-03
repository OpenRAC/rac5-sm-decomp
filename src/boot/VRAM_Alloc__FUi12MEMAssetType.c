/* Allocate linear VRAM, preserving the retail limit and type comparison.
 * The 19 totals and the running offset use unsigned 32-bit storage. */
typedef struct {
    unsigned int info;
    unsigned int offset;
} tVramEntry;

extern int g_vram_field18;
extern unsigned int g_vram_field1C;
extern unsigned int g_vram_state[19];
extern tVramEntry D_01FD3108[];

unsigned int VRAM_Alloc__FUi12MEMAssetType(unsigned int size, int type) {
    int n = g_vram_field18;
    unsigned int offset;
    unsigned int sz = size + 15;

    sz &= ~15;
    if (n < 64) {
        if (g_vram_field1C + sz <= 0x3FFFFF) {
            if (type < 19) {
                g_vram_state[type] += sz;
            }
            offset = g_vram_field1C;
            D_01FD3108[n].info = sz | ((unsigned int)type << 24);
            D_01FD3108[n].offset = offset;
            g_vram_field1C += 0x2000 + sz;
            g_vram_field18++;
            return offset;
        }
    }
    return 0;
}
