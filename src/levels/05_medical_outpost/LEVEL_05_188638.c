/* RAC5 role
 * Symbol: func_188638
 * Name: DrawPulsingFloorMarker
 * Kind: descriptive
 * Subsystem: Level 05 boss / Effects
 * Confidence: medium
 * Behavior: Draws a flat marker under the given object when its flags word
 *   has bit 0 set and bit 5 clear. The marker uses the object's x and z, the
 *   fixed height 27.876, the direction D_00206D88 and texture D_001E565C. Its
 *   size is the radius of the object's current model part times a factor that
 *   goes from 1.5 to 0.5 and back as the phase runs from 0 to 1. The first
 *   parameter is not used.
 * Evidence: func_07D220 draws a textured quad at a point with a direction
 *   and a size, and the matrix calls bracket it in the same way as in the
 *   accepted shadow drawing of the level. The fixed height is a constant in
 *   the code; the object that owns the callback is not identified.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x188638; one complete USA placement
 */

/* LEVEL_05.REL:0x188638 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x38];
    float radius;
} Mesh;

typedef struct {
    char pad00[4];
    Mesh *mesh;
    char pad08[0x2C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Model;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char part;
    char pad45[0x64 - 0x45];
    unsigned int flags;
    char pad68[8];
    float phase;
} Object;

extern int D_001E565C;
extern Vec3 D_00206D88;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void func_001228(void);
extern void func_07D220(const Vec3 *center, const Vec3 *direction, int texture, float size);
extern void func_0A01F0(void);
extern void func_0A06D0(int enable, int mode);
extern void func_0A14E0(int texture);

static __inline__ float Pulse(float phase)
{
    if (phase <= 0.5f)
        return 1.0f - phase * 2.0f;
    return (phase - 0.5f) * 2.0f;
}

void func_188638(void *unused, Object *object)
{
    Vec3 center;
    float size;

    if (object != 0 && (object->flags & 0x21) == 1) {
        center.y = 27.876f;
        center.x = object->position.x;
        center.z = object->position.z;
        func_0A14E0(D_001E565C);
        size = (Pulse(object->phase) + 0.5f) * object->model->parts[object->part].mesh->radius;
        Gum_UpdateMatrix();
        func_0A01F0();
        Gum_MatrixMode(2);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_UpdateMatrix();
        func_001228();
        func_0A01F0();
        func_0A06D0(1, 2);
        func_07D220(&center, &D_00206D88, 0x70, size);
        Gum_MatrixMode(2);
        Gum_PopMatrix();
    }
}
