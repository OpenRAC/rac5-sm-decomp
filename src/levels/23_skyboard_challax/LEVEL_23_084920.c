/* RAC5 role
 * Symbol: func_084920
 * Name: SetupShadowCamera
 * Kind: descriptive
 * Subsystem: Rendering / Shadow camera
 * Confidence: high
 * Behavior: Sets up the projection and the view of an extra camera at a
 *   given point. It stores the point, loads either a flat projection of the
 *   given size or a perspective one, and keeps that matrix. The point to look
 *   at is above the camera by the given lift, or in the direction that
 *   func_084488 returns, mixed with a default direction. It then stores the
 *   view matrix and sets a ready flag.
 * Evidence: The matrix calls are the named Gum functions of the graphics
 *   library: Ortho, Perspective, LookAt and StoreMatrix. D_001C96C8 and
 *   D_001C96B8 receive the position and the target, D_00211B00 and D_00211AC0
 *   the two matrices. LEVEL_01:0x0949D0 and its copies call it before they
 *   draw the player parts into gRT_ShadowBuffer. What the byte D_001C96D8
 *   tells other code is not established. The scale factor 1 of the stored
 *   position is a guess and has no effect.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x084920; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x084920 */
typedef struct {
    float x, y, z;
} Vec3;

extern Vec3 D_001E3170;
extern Vec3 D_001C96C8;
extern Vec3 D_001C96B8;
extern float D_001C9764;
extern char D_001C96D8;
extern char D_00211B00[];
extern char D_00211AC0[];
extern void MatrixMode(int) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Ortho(float, float, float, float, float, float) __asm__("Ortho__Q34scee3Psp3Gumffffff");
extern void StoreMatrix(void *) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Perspective(float, float, float, float) __asm__("Perspective__Q34scee3Psp3Gumffff");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void LookAt(Vec3 *, const Vec3 *, Vec3 *) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern Vec3 *func_084488(Vec3 *);

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void func_084920(Vec3 *eye, int ortho, float size, float lift)
{
    Vec3 up;
    Vec3 look;
    Vec3 dflt;
    Vec3 blend;
    float w;
    float t;
    float u;

    up = D_001E3170;
    if (ortho) {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
    }
    D_001C96C8 = *eye;
    /* FAKEMATCH: scales the position by 1, which changes nothing. Two registers in retail show one more use of y or z
     * of D_001C96C8 next to the copy; no instruction of it is left, so what the use was is a guess. */
    Scale(&D_001C96C8, 1.0f);
    MatrixMode(0);
    LoadIdentity();
    if (ortho) {
        w = size * 1.1f;
        Ortho(-w, w, -w, w, 0.1f, 1000.0f);
        StoreMatrix(D_00211B00);
    } else {
        Perspective(0.785f, 1.0f, 1.0f, 4.0f);
        StoreMatrix(D_00211B00);
        LoadIdentity();
        Perspective(0.785f, 1.0f, 1.0f, 100.0f);
    }
    UpdateMatrix();
    func_084488(&look);
    if (ortho) {
        D_001C96B8.x = eye->x;
        D_001C96B8.y = eye->y + lift;
        D_001C96B8.z = eye->z;
    } else {
        t = D_001C9764;
        u = 1.0f - t;
        dflt = D_001E3170;
        blend.x = t * dflt.x + u * look.x;
        blend.y = t * dflt.y + u * look.y;
        blend.z = t * dflt.z + u * look.z;
        D_001C96B8.x = eye->x + blend.x * lift;
        D_001C96B8.y = eye->y + blend.y * lift;
        D_001C96B8.z = eye->z + blend.z * lift;
    }
    MatrixMode(1);
    LoadIdentity();
    LookAt(&D_001C96B8, eye, &up);
    StoreMatrix(D_00211AC0);
    UpdateMatrix();
    D_001C96D8 = 1;
}
