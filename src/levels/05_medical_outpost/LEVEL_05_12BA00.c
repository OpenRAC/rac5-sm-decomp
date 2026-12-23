/* RAC5 role
 * Symbol: func_12BA00
 * Name: DrawGroundShadow
 * Kind: descriptive
 * Subsystem: Renderer / Shadows
 * Confidence: high
 * Behavior: Draws the shadow of an object on the ground below it. The object
 *   is first rendered in one color into the auxiliary target. When that
 *   succeeds, the ground is searched up to 50 units below the object; if a
 *   surface is found, a square with the mesh radius is drawn 0.001 above the
 *   hit with that target as texture, facing the fixed direction D_00206D88.
 *   The matrix stack and the depth test mode are restored at the end.
 * Evidence: The same sequence of calls draws shadows for listed entities in
 *   the accepted function at LEVEL_01:0x080130. func_07CFA8 renders the tinted
 *   object, func_01F768 is the ground query, func_0A4288 binds gRT_AuxBuffer
 *   and func_07D220 draws the square. The first argument is not read and the
 *   caller is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x12BA00; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x12BA00 */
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
extern float D_0021B404;
extern const Vec3 D_00206D88;

extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int mode);
extern void PushMatrix__Q34scee3Psp3Gumv(void);
extern void PopMatrix__Q34scee3Psp3Gumv(void);
extern void LoadIdentity__Q34scee3Psp3Gumv(void);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern int func_07CFA8(Obj *obj, unsigned int tint, float dy);
extern int func_01F768(float depth, float *out, Surface *surface, Vec3 *pos, int a, int b);
extern void func_0A4288(void *target, int a);
extern void func_0A01F0(void);
extern void func_001228(void);
extern void func_0A06D0(int enable, int mode);
extern void func_07D220(const Vec3 *center, const Vec3 *direction, int texture, float size);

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
    func_01F768(pos->y - D_0021B404, distance, surface, pos, 0x28, 0);
    return surface->kind != 0;
}

void func_12BA00(void *unused, Obj *obj)
{
    Surface surface;
    Vec3 at;
    float distance;

    if (func_07CFA8(obj, 0x48, 15.0f)) {
        if (FindGround(&obj->pos, &distance, &surface)) {
            float radius;
            Copy(&at, &obj->pos);
            at.y -= distance + SHADOW_OFFSET;
            func_0A4288(gRT_AuxBuffer, 1);
            radius = obj->model->parts[obj->part].mesh->radius;
            UpdateMatrix__Q34scee3Psp3Gumv();
            func_0A01F0();
            MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
            PushMatrix__Q34scee3Psp3Gumv();
            LoadIdentity__Q34scee3Psp3Gumv();
            UpdateMatrix__Q34scee3Psp3Gumv();
            func_001228();
            func_0A01F0();
            func_0A06D0(1, 2);
            func_07D220(&at, &D_00206D88, 0x48, radius);
            func_0A06D0(0, 2);
            MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
            PopMatrix__Q34scee3Psp3Gumv();
        }
    }
}
