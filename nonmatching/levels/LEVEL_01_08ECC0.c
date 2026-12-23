/* RAC5 role
 * Symbol: func_08ECC0
 * Name: SetupShadowCamera
 * Kind: descriptive
 * Subsystem: Rendering / Shadow camera
 * Confidence: high
 * Behavior: Sets up the projection and the view of an extra camera at a
 *   given point. It stores the point, loads either a flat projection of the
 *   given size or a perspective one, and keeps that matrix. The point to
 *   look at is above the camera by the given lift, or in the direction that
 *   func_08E828 returns, mixed with a default direction. It then stores the
 *   view matrix, sets a ready flag and returns 1.
 * Evidence: The matrix calls are the named Gum functions of the graphics
 *   library: Ortho, Perspective, LookAt and StoreMatrix. D_001F62C8 and
 *   D_001F62B8 receive the position and the target, D_002406C0 and
 *   D_00240680 the two matrices. LEVEL_01:0949D0 calls the body before it
 *   draws the player parts into gRT_ShadowBuffer. What the byte D_001F62D8
 *   tells other code is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x08ECC0; 20 USA placements
 */

/* USA LEVEL_01.REL:0x08ECC0, 668 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 668 bytes; 4 differing words by position, 4 after alignment; first difference
 * +0x6C. No matching credit.
 * Remaining difference: two registers: the high half of the address of D_001F62C8 is in $v1
 * in retail and in $v0 here, and the copied third word the other way round. That address is
 * the only value of its block, so another value in $v0 has to end right before it. A
 * constructor that writes straight into D_001F62C8 would give that, but the compiler builds
 * the value on the stack first, because the source is read through a pointer.
 * Reopen with a statement that leaves a value in $v0 before the vector copy.
 */
/* LEVEL_01:0x08ECC0 -- sets up the projection and view matrices for the camera. */
typedef struct {
    float x, y, z;
} Vec3;

extern Vec3 D_0020FFF0;
extern Vec3 D_001F62C8;
extern Vec3 D_001F62B8;
extern float D_001F6364;
extern char D_001F62D8;
extern char D_002406C0[];
extern char D_00240680[];
extern void MatrixMode(int) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Ortho(float, float, float, float, float, float) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void StoreMatrix(void *) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Perspective(float, float, float, float) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void LookAt(Vec3 *, const Vec3 *, Vec3 *) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern Vec3 *func_08E828(Vec3 *);

void func_08ECC0(Vec3 *eye, int ortho, float size, float lift)
{
    Vec3 up;
    Vec3 look;
    Vec3 dflt;
    Vec3 blend;
    float w;
    float t;
    float u;

    up = D_0020FFF0;
    if (ortho) {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
    }
    D_001F62C8 = *eye;
    MatrixMode(0);
    LoadIdentity();
    if (ortho) {
        w = size * 1.1f;
        Ortho(-w, w, -w, w, 0.1f, 1000.0f);
        StoreMatrix(D_002406C0);
    } else {
        Perspective(0.785f, 1.0f, 1.0f, 4.0f);
        StoreMatrix(D_002406C0);
        LoadIdentity();
        Perspective(0.785f, 1.0f, 1.0f, 100.0f);
    }
    UpdateMatrix();
    func_08E828(&look);
    if (ortho) {
        D_001F62B8.x = eye->x;
        D_001F62B8.y = eye->y + lift;
        D_001F62B8.z = eye->z;
    } else {
        t = D_001F6364;
        u = 1.0f - t;
        dflt = D_0020FFF0;
        blend.x = t * dflt.x + u * look.x;
        blend.y = t * dflt.y + u * look.y;
        blend.z = t * dflt.z + u * look.z;
        D_001F62B8.x = eye->x + blend.x * lift;
        D_001F62B8.y = eye->y + blend.y * lift;
        D_001F62B8.z = eye->z + blend.z * lift;
    }
    MatrixMode(1);
    LoadIdentity();
    LookAt(&D_001F62B8, eye, &up);
    StoreMatrix(D_00240680);
    UpdateMatrix();
    D_001F62D8 = 1;
}
