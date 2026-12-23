/* RAC5 role
 * Symbol: func_1B32A0
 * Name: DrawMobyWithGroundSprite
 * Kind: descriptive
 * Subsystem: Rendering / Actors
 * Confidence: medium
 * Behavior: Render callback of one actor. It does nothing when the actor is
 *   more than ten units from the point D_0026F558 on the ground plane.
 *   Otherwise it saves and sets the render state with func_1B3030, renders the
 *   tinted actor into the auxiliary target, and when that succeeds draws one
 *   ground sprite with the scale of the actor's mesh at the actor's place and
 *   at the height of the point. It then restores the render state with
 *   func_1B3100. Returns nothing.
 * Evidence: func_087878 is documented as rendering an object tinted into the
 *   auxiliary target and func_087AF0 as drawing one square ground sprite. The
 *   accepted callback LEVEL_08_1B31D0 has the same calls without the distance
 *   test, and LEVEL_08_1B10F8 queues this one with the actor as argument.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B32A0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B32A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x38];
    float scale;
} Mesh;

typedef struct {
    char pad00[4];
    Mesh *mesh;
    char pad08[0x2C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Class;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *class_data;
    unsigned char part;
} Object;

extern char gRT_AuxBuffer[];
extern const float D_00261B08[];
extern const Vec3 D_0026F558;

extern int func_1B3030(void);
extern void func_1B3100(int restore);
extern int func_087878(Object *object, unsigned int tint, float offset);
extern void func_0B05C0(void *target, int mode);
extern void func_087AF0(const Vec3 *position, const float *direction, int texture, float size);

static __inline__ float DistanceSquaredXZ(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void CopyXZ(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

void func_1B32A0(Object *object)
{
    Vec3 position;
    int restore;

    if (DistanceSquaredXZ(&D_0026F558, &object->position) > 100.0f)
        return;
    restore = func_1B3030();
    position.y = D_0026F558.y;
    CopyXZ(&position, &object->position);
    if (func_087878(object, 0x4F, 0.6f)) {
        func_0B05C0(gRT_AuxBuffer, 1);
        func_087AF0(&position, D_00261B08, 0x3F, object->class_data->parts[object->part].mesh->scale);
    }
    func_1B3100(restore);
}
