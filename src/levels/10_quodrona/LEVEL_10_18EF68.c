/* RAC5 role
 * Symbol: func_18EF68
 * Name: DrawGroundDisc
 * Kind: descriptive
 * Subsystem: Effects / Ground marker
 * Confidence: medium
 * Behavior: Draws one textured disc with the size stored in the object's
 *   state, at the object's x and z and at the fixed height 32. It sets the
 *   matrix and the drawing states for it and restores them afterwards, with
 *   state 7 turned on again only when it was on before.
 * Evidence: func_0801B0 draws a textured square around a center with a given
 *   direction and size, func_0A4038 selects the texture D_001FF2DC, and
 *   func_0A1A70, func_0A1A48 and func_0A1A28 read, clear and set a drawing
 *   state. Which object uses it is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18EF68; one complete USA placement
 */

/* LEVEL_10.REL:0x18EF68 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0xA0];
    float size;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x58 - 0x3C];
    State *state;
} Object;

extern int D_001FF2DC;
extern const Vec3 D_00220E08;
extern void MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern int func_0A1A70(int state);
extern void func_0A1A48(int state);
extern void func_0A1A28(int state);
extern void func_0A1BB8(float u, float v);
extern void func_0A6970(int a);
extern void func_0A1CD8(int enabled);
extern void func_0A1CE0(int a, int b, int c, int d, unsigned int e);
extern void func_0A1B40(unsigned int color);
extern void func_0A1B30(int a);
extern void func_0A4038(int texture);
extern void func_0801B0(const Vec3 *center, const Vec3 *direction, int texture, float size);

void func_18EF68(Object *object)
{
    State *state = object->state;
    int enabled = func_0A1A70(7) != 0;
    Vec3 center;

    func_0A1A48(7);
    MatrixMode(2);
    PushMatrix();
    LoadIdentity();
    UpdateMatrix();
    func_0A1BB8(1.0f, 1.0f);
    func_0A6970(0xFF);
    func_0A1CD8(1);
    func_0A1A48(5);
    func_0A1A48(0);
    func_0A1A28(9);
    func_0A1A28(1);
    func_0A1A28(4);
    func_0A1CE0(0, 2, 3, 0, 0);
    func_0A1A48(10);
    func_0A1B40(0xFFFFFFFF);
    func_0A1B30(0);
    center.x = object->position.x;
    center.z = object->position.z;
    center.y = 32.0f;
    func_0A4038(D_001FF2DC);
    func_0801B0(&center, &D_00220E08, 0x80, state->size);
    if (enabled)
        func_0A1A28(7);
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0A1A28(5);
    func_0A1A28(1);
}
