/* RAC5 role
 * Symbol: func_1B21F8
 * Name: ShieldBubble_DisturbNet
 * Kind: descriptive
 * Subsystem: Moby / ShieldBubble
 * Confidence: high
 * Behavior: Does nothing when the object's current model part is not of type
 *   0x10000006. Otherwise it transforms the given position with the matrix
 *   that func_1224C0 builds for the object, finds the nearest point of the
 *   part's net, limits the strength to the range 0 to 1 and stores 30000 times
 *   the strength in the object's slot for that point.
 * Evidence: func_1B33E0 returns the index of the net point nearest to a
 *   position and func_1B34D8 writes a 16-bit value into the slot of a point.
 *   The accepted hit reaction of the ShieldBubble, at LEVEL_10:0x1B2328, calls
 *   it with a hit position and a table value divided by 30000.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B21F8; one complete USA placement
 */

/* LEVEL_10.REL:0x1B21F8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int pad00;
    int type;
    char pad08[0x14];
    char *mesh;
} PartInfo;

typedef struct {
    int pad00;
    PartInfo *info;
    char pad08[0x2C];
} Part;

typedef struct {
    int pad00;
    Part *parts;
} Model;

typedef struct {
    char pad00[0x40];
    Model *model;
    unsigned char part;
} Object;

extern int func_1224C0(float *out, Object *object);
extern void func_123FF0(Vec4 *out, float *matrix, const float *in);
extern unsigned int func_1B33E0(Object *object, Vec4 point);
extern void func_1B34D8(Object *object, char *mesh, unsigned int index, short strength);

static __inline__ Part *PartAt(Part *const *parts, int index)
{
    int offset = index * sizeof(Part);

    return (Part *)(offset + (int)*parts);
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

void func_1B21F8(Object *object, const float *position, float strength)
{
    float matrix[16];
    Vec4 point;
    float low;
    float high;
    unsigned int index;
    char *mesh;

    if (PartAt(&object->model->parts, object->part)->info->type != 0x10000006)
        return;
    func_1224C0(matrix, object);
    func_123FF0(&point, matrix, position);
    index = func_1B33E0(object, point);
    mesh = PartAt(&object->model->parts, object->part)->info->mesh;
    if (mesh != 0) {
        low = 0.0f;
        high = 1.0f;
        strength = *Clamp(&strength, &low, &high);
        func_1B34D8(object, mesh, index, (short)(int)(strength * 30000.0f));
    }
}
