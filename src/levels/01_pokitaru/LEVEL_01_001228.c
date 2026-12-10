/* USA LEVEL_01.REL copy of the accepted boot source src/boot/CAMERA_CommitToDisplay__Fv.c (boot 0x01E68B18),
   placed at 0x001228..+328. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
/* w14/T01 — CAMERA_CommitToDisplay__Fv
 * Reconstructed from the retail disassembly: commit the camera matrices,
 * build the frustum and the screen matrix, then install it.
 */
typedef struct MATRIX4 { float m[16]; } MATRIX4;
typedef struct ClipPlanes ClipPlanes;

typedef struct tCAMERA {
    MATRIX4 matrix;            /* 0x00 */
    unsigned char pad0[0x80 - 0x40];
    float f80;                 /* 0x80 */
    float f84;                 /* 0x84 */
    float f88;                 /* 0x88 */
    float f8C;                 /* 0x8C */
    unsigned char pad1[0xF4 - 0x90];
    float fF4;                 /* 0xF4 */
    float fF8;                 /* 0xF8 */
    unsigned char pad2[0x10C - 0xFC];
    float f10C;                /* 0x10C */
    float f110;                /* 0x110 */
} tCAMERA;

extern tCAMERA *D_001EF248;      /* 0x01EDE330 */
extern MATRIX4 D_0022B890; /* 0x01F61B70 */

void func_07B338(const MATRIX4 *matrix);
void func_07B360(float nearZ, float farZ, float fovy, float aspect);
void func_07BFE8(void);
void func_07B628(MATRIX4 *matrix, int a, int b, int c);
void func_07B380(ClipPlanes *planes);
void func_0A5D70(int x, int y, int w, int h);
void func_0A5D20(int x, int y);
void dlib_ms_screen_matrix__FPfiiiiii(float *matrix, int a, int b, int c, int d,
                           int e, int f);
void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int mode);
void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(MATRIX4 *matrix);
void func_0A1C30(void);

void CAMERA_CommitToDisplay__Fv(void) {
    int ox;
    int oy;

    func_07B338(&D_001EF248->matrix);
    func_07B360(D_001EF248->fF4, D_001EF248->fF8, D_001EF248->f10C,
                            D_001EF248->f110);
    func_07BFE8();
    func_07B628(0, 0, 0, 0);
    func_07B380(0);

    ox = (0x1000 - (int)D_001EF248->f88) / 2;
    oy = (0x1000 - (int)D_001EF248->f8C) / 2 - (int)D_001EF248->f84;
    func_0A5D70(0x800, 0x800, (int)D_001EF248->f88, (int)D_001EF248->f8C);
    func_0A5D20(ox, oy);

    dlib_ms_screen_matrix__FPfiiiiii(D_0022B890.m, (int)D_001EF248->f80,
                          (int)D_001EF248->f84, (int)D_001EF248->f88,
                          (int)-D_001EF248->f8C, 0xFFFFFF, 0);
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(4);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&D_0022B890);
    func_0A1C30();
}
