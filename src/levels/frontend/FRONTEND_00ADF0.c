/* RAC5 role
 * Symbol: func_00ADF0
 * Name: DrawScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Draws a full-screen rectangle in the fade colour when the fade
 *   record has a nonzero alpha and is active. It saves the current matrix,
 *   loads an identity matrix with a translation of 1792 and 1840, draws a 512
 *   by 416 rectangle, and then restores the saved matrix. It returns nothing.
 * Evidence: func_006120, func_0062A0, func_006200 and func_006320 are the
 *   scee::Psp::Gum calls MatrixMode, StoreMatrix, LoadMatrix and UpdateMatrix.
 *   The colour is built from the 24-bit value at 0x0C and the alpha at 0x08 of
 *   the record.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00ADF0; one complete USA placement
 */

/* FRONTEND.REL:0x00ADF0 */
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

extern void func_00BC68(void);
extern void func_00C050(void);
extern void func_006120(int mode);
extern void func_0062A0(Matrix4 *m);
extern void func_006200(const Matrix4 *m);
extern void func_006320(void);
extern void func_00A150(short x, short y, short width, short height, unsigned int color, unsigned int depth);

void func_00ADF0(Fade *f)
{
    if (f->alpha == 0) {
        return;
    }
    if (f->active == 0) {
        return;
    }
    func_00BC68();
    func_00C050();
    {
        Matrix4 view = { { {
            { 1.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f, 0.0f },
            { 1792.0f, 1840.0f, 0.0f, 1.0f }
        } } };
        Matrix4 saved;

        func_006120(5);
        func_0062A0(&saved);
        func_006200(&view);
        func_006320();
        func_00A150(0, 0, 0x200, 0x1A0, (f->colour & 0x00FFFFFF) | (f->alpha << 24), 0x00FFFFFF);
        func_006200(&saved);
        func_006320();
    }
}
