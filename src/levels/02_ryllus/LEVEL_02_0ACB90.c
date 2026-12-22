/* RAC5 role
 * Symbol: func_0ACB90
 * Name: DrawScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Draws a full-screen rectangle in the fade colour when the fade
 *   record has a nonzero alpha and is active. It saves the current matrix,
 *   loads an identity matrix with a translation of 1792 and 1840, draws a 512
 *   by 416 rectangle, and then restores the saved matrix. It returns nothing.
 * Evidence: The matrix calls are the named scee::Psp::Gum functions, and
 *   func_0ABCD0 is the body named UTIL_DrawFlatShadedRect. The colour is built
 *   from the 24-bit value at 0x0C and the alpha at 0x08 of the record.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0ACB90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0ACB90 */
typedef struct Fade {
    char pad00[8];
    unsigned int alpha;
    unsigned int colour;
    char pad10[5];
    unsigned char active;
} Fade;

typedef struct Matrix4 {
    union {
        float m[4][4];
        float f[16];
    } u;
} Matrix4;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(Matrix4 *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(const Matrix4 *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

extern void func_0AF928(void);
extern void func_0AFD10(void);
extern void func_0ABCD0(int x, int y, int width, int height, unsigned int color, unsigned int depth);

void func_0ACB90(Fade *f)
{
    if (f->alpha == 0) {
        return;
    }
    if (f->active == 0) {
        return;
    }
    func_0AF928();
    func_0AFD10();
    {
        Matrix4 view = { { {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f },
            { 1792.0f, 1840.0f, 0.0f, 1.0f }
        } } };
        Matrix4 saved;

        Gum_MatrixMode(5);
        Gum_StoreMatrix(&saved);
        Gum_LoadMatrix(&view);
        Gum_UpdateMatrix();
        func_0ABCD0(0, 0, 0x200, 0x1A0, (f->colour & 0x00FFFFFF) | (f->alpha << 24), 0x00FFFFFF);
        Gum_LoadMatrix(&saved);
        Gum_UpdateMatrix();
    }
}
