/* RAC5 role
 * Symbol: func_094528
 * Name: DrawOverlayBar
 * Kind: descriptive
 * Subsystem: HUD / Screen overlay
 * Confidence: medium
 * Behavior: When the overlay record has a nonzero alpha and is active, saves
 *   the current matrix, loads an identity matrix with a translation of 1792
 *   and 1840, and draws a 512 by 208 rectangle in the overlay colour. The
 *   first argument selects the upper or the lower half of the screen. The
 *   saved matrix is loaded again before returning.
 * Evidence: The Gum matrix imports bracket the call to func_093540, which
 *   receives the rectangle and a colour built from the words at 0x08 and 0x0C.
 *   The accepted caller passes one of the two halves or a stored value. The
 *   body follows the full-screen fade of the other levels.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x094528; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x094528 */
typedef struct {
    char pad00[8];
    unsigned int alpha;
    unsigned int colour;
    char pad10[5];
    unsigned char active;
} Overlay;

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

extern void func_096718(void);
extern void func_096B00(void);
extern void func_093540(short x, short y, short width, short height, unsigned int color, unsigned int depth);

void func_094528(int half, Overlay *o)
{
    if (o->alpha == 0) {
        return;
    }
    if (o->active == 0) {
        return;
    }
    func_096718();
    func_096B00();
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
        switch (half) {
        case 0:
        default:
            func_093540(0, 0, 0x200, 0xD0, (o->colour & 0x00FFFFFF) | (o->alpha << 24), 0x00FFFFFF);
            break;
        case 1:
            func_093540(0, 0xD0, 0x200, 0xD0, (o->colour & 0x00FFFFFF) | (o->alpha << 24), 0x00FFFFFF);
            break;
        }
        Gum_LoadMatrix(&saved);
        Gum_UpdateMatrix();
    }
}
