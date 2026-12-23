/* RAC5 role
 * Symbol: func_07FED0
 * Name: SetupShadowCamera
 * Kind: descriptive
 * Subsystem: Rendering / Shadow camera
 * Confidence: high
 * Behavior: Sets up the projection and the view of an extra camera at a
 *   given point. It stores the point, loads either a flat projection of the
 *   given size or a perspective one, and keeps that matrix. The point to look
 *   at is above the camera by the given lift, or in the direction that
 *   func_07FA38 returns, mixed with a default direction. It then stores the
 *   view matrix and sets a ready flag.
 * Evidence: The matrix calls are the named Gum functions of the graphics
 *   library: Ortho, Perspective, LookAt and StoreMatrix. D_001A42F8 and
 *   D_001A42E8 receive the position and the target, D_001F6B40 and D_001F6B00
 *   the two matrices. LEVEL_01:0x0949D0 and its copies call it before they
 *   draw the player parts into gRT_ShadowBuffer. What the byte D_001A4308
 *   tells other code is not established. The scale factor 1 of the stored
 *   position is a guess and has no effect.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x07FED0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x07FED0 */
typedef struct {
    float x, y, z;
} Vec3;

extern Vec3 D_001C4D20;
extern Vec3 D_001A42F8;
extern Vec3 D_001A42E8;
extern float D_001A4394;
extern char D_001A4308;
extern char D_001F6B40[];
extern char D_001F6B00[];
extern void MatrixMode(int) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Ortho(float, float, float, float, float, float) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void StoreMatrix(void *) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Perspective(float, float, float, float) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void LookAt(Vec3 *, const Vec3 *, Vec3 *) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern Vec3 *func_07FA38(Vec3 *);

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void func_07FED0(Vec3 *eye, int ortho, float size, float lift)
{
    Vec3 up;
    Vec3 look;
    Vec3 dflt;
    Vec3 blend;
    float w;
    float t;
    float u;

    up = D_001C4D20;
    if (ortho) {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
    }
    D_001A42F8 = *eye;
    /* FAKEMATCH: scales the position by 1, which changes nothing. Two registers in retail show one more use of y or z
     * of D_001A42F8 next to the copy; no instruction of it is left, so what the use was is a guess. */
    Scale(&D_001A42F8, 1.0f);
    MatrixMode(0);
    LoadIdentity();
    if (ortho) {
        w = size * 1.1f;
        Ortho(-w, w, -w, w, 0.1f, 1000.0f);
        StoreMatrix(D_001F6B40);
    } else {
        Perspective(0.785f, 1.0f, 1.0f, 4.0f);
        StoreMatrix(D_001F6B40);
        LoadIdentity();
        Perspective(0.785f, 1.0f, 1.0f, 100.0f);
    }
    UpdateMatrix();
    func_07FA38(&look);
    if (ortho) {
        D_001A42E8.x = eye->x;
        D_001A42E8.y = eye->y + lift;
        D_001A42E8.z = eye->z;
    } else {
        t = D_001A4394;
        u = 1.0f - t;
        dflt = D_001C4D20;
        blend.x = t * dflt.x + u * look.x;
        blend.y = t * dflt.y + u * look.y;
        blend.z = t * dflt.z + u * look.z;
        D_001A42E8.x = eye->x + blend.x * lift;
        D_001A42E8.y = eye->y + blend.y * lift;
        D_001A42E8.z = eye->z + blend.z * lift;
    }
    MatrixMode(1);
    LoadIdentity();
    LookAt(&D_001A42E8, eye, &up);
    StoreMatrix(D_001F6B00);
    UpdateMatrix();
    D_001A4308 = 1;
}
