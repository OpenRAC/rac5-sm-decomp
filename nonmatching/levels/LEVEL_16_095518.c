/* LEVEL_16.REL USA 0x095518.
 * Isolated pinned route, GNU EE assembler. 328/336 linked bytes, 52 unequal words, first +0x1C.
 * Recover the paired matrix lifetimes and settle the local draw-helper contract before retrying the prologue and named offsets.
 */
typedef struct {
    float values[16];
} Matrix;

struct Entry {
    char pad00[8];
    unsigned int opacity;
    unsigned int color;
    char pad10[5];
    unsigned char active;
    char pad16[2];
};

extern void func_097708(void);
extern void func_097AF0(void);
extern void func_094530(int x, int y, int w, int h, unsigned int color, unsigned int mask);
extern void *memset(void *destination, int value, unsigned int size);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(Matrix *matrix) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

void func_095518(int mode, struct Entry *entry)
{
    Matrix screen;
    Matrix previous;

    if (entry->opacity == 0 || entry->active == 0)
        return;

    func_097708();
    func_097AF0();
    memset(&screen, 0, sizeof(screen));
    screen.values[12] = 1792.0f;
    screen.values[13] = 1840.0f;
    screen.values[15] = 1.0f;
    screen.values[0] = 1.0f;
    screen.values[5] = 1.0f;
    screen.values[10] = 1.0f;
    Gum_MatrixMode(5);
    Gum_StoreMatrix(&previous);
    Gum_LoadMatrix(&screen);
    Gum_UpdateMatrix();

    if (mode == 1)
        func_094530(0, 208, 512, 208, (entry->opacity << 24) | (entry->color & 0xFFFFFF), 0xFFFFFF);
    else
        func_094530(0, 0, 512, 208, (entry->opacity << 24) | (entry->color & 0xFFFFFF), 0xFFFFFF);

    Gum_LoadMatrix(&previous);
    Gum_UpdateMatrix();
}
