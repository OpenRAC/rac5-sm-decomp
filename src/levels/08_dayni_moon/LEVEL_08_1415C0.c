/* RAC5 role
 * Symbol: func_1415C0
 * Name: DrawGroundShadow
 * Kind: descriptive
 * Subsystem: Renderer / Shadows
 * Confidence: high
 * Behavior: Draws the shadow of an object on the ground below it. The object
 *   is first rendered in one color into the auxiliary target. When that
 *   succeeds, the ground is searched up to 50 units below the object; if a
 *   surface is found, a square with the mesh radius is drawn 0.001 above the
 *   hit with that target as texture, facing the fixed direction D_00261B08.
 *   The matrix stack and the depth test mode are restored at the end.
 * Evidence: The same sequence of calls draws shadows for listed entities in
 *   the accepted function at LEVEL_01:0x080130. func_087878 renders the tinted
 *   object, func_020EE8 is the ground query, func_0B05C0 binds gRT_AuxBuffer
 *   and func_087AF0 draws the square. The first argument is not read and the
 *   caller is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1415C0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1415C0 */
typedef struct {
    float x;
    float y;
    float z;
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
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char part;
} Obj;

typedef struct {
    float normal[3];
    short color[2];
    Obj *obj;
    int kind;
} Surface;

#define SHADOW_OFFSET -0.001f /* keeps the shadow above the ground */

extern char gRT_AuxBuffer[];
extern float D_0027E984;
extern const Vec3 D_00261B08;

extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int mode);
extern void PushMatrix__Q34scee3Psp3Gumv(void);
extern void PopMatrix__Q34scee3Psp3Gumv(void);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern int func_087878(Obj *obj, unsigned int tint, float dy);
extern int func_020EE8(float depth, float *out, Surface *surface, Vec3 *pos, int a, int b);
extern void func_0B05C0(void *target, int a);
extern void func_0AC528(void);
extern void func_001228(void);
extern void func_0ACA08(int enable, int mode);
extern void func_087AF0(const Vec3 *center, const Vec3 *direction, int texture, float size);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int FindGround(Vec3 *pos, float *distance, Surface *surface)
{
    *distance = 50.0f;
    surface->kind = 0;
    func_020EE8(pos->y - D_0027E984, distance, surface, pos, 0x28, 0);
    return surface->kind != 0;
}

void func_1415C0(void *unused, Obj *obj)
{
    Surface surface;
    Vec3 at;
    float distance;

    if (func_087878(obj, 0x48, 15.0f)) {
        if (FindGround(&obj->pos, &distance, &surface)) {
            float radius;
            Copy(&at, &obj->pos);
            at.y -= distance + SHADOW_OFFSET;
            func_0B05C0(gRT_AuxBuffer, 1);
            radius = obj->model->parts[obj->part].mesh->radius;
            UpdateMatrix__Q34scee3Psp3Gumv();
            func_0AC528();
            MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
            PushMatrix__Q34scee3Psp3Gumv();
            LoadIdentity__Q34scee3Psp3Gumv();
            UpdateMatrix__Q34scee3Psp3Gumv();
            func_001228();
            func_0AC528();
            func_0ACA08(1, 2);
            func_087AF0(&at, &D_00261B08, 0x48, radius);
            func_0ACA08(0, 2);
            MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
            PopMatrix__Q34scee3Psp3Gumv();
        }
    }
}
