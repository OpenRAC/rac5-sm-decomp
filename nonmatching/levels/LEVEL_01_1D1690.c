/* USA LEVEL_01.REL:0x1D1690. 504 of 708 bytes, 176 differing words starting at +0x04 with pinned.
 * Recover the per-axis position stores and verify the sweep request layout.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 vec; float w; } Row;
typedef struct { Row right, up, forward, pos; } Mat4;
typedef struct { Vec3 columns[4]; } Mat43;

typedef struct {
    char reserved[0x3C];
    unsigned int surface_flags;
} ModelData;

typedef struct {
    char reserved[0x10];
    ModelData *data;
} Model;

typedef struct {
    Mat4 frame;
    Model *model;
    char reserved[0x64 - 0x44];
    unsigned int flags;
} Object;

typedef struct {
    Vec3 direction;
    char reserved[4];
    Object *object;
    int kind;
} Contact;

typedef struct Effect Effect;
typedef struct Emitter Emitter;
typedef struct Params Params;
typedef struct {
    const Effect *effect;
    const Params *params;
    const Vec3 *pos;
    const Vec3 *side;
    const Vec3 *normal;
    Object *attached;
} Request;

extern void func_126A00(Mat43 *inverse, const Mat4 *frame);
extern void func_125FE0(Vec3 *, const Mat43 *, const Vec3 *);
extern void func_125C08(Vec3 *, const Mat43 *, const Vec3 *);
extern void func_1DFEC0(Emitter *, const Request *, int, float, float);

void func_1D1690(Emitter *emitter, const Mat4 *frame, const Contact *contact,
                 const Effect *effect, const Params *params, const void *use_up)
{
    Vec3 pos = frame->pos.vec;
    Vec3 normal, side;
    Request request;
    const Vec3 *axis = use_up ? &frame->up.vec : &frame->right.vec;

    normal.x = -axis->x;
    normal.y = -axis->y;
    normal.z = -axis->z;
    side.x = contact->direction.y * normal.z - contact->direction.z * normal.y;
    side.y = contact->direction.z * normal.x - contact->direction.x * normal.z;
    side.z = contact->direction.x * normal.y - contact->direction.y * normal.x;
    pos.x += frame->forward.vec.x * 0.0f;
    pos.y += frame->forward.vec.y * 0.0f;
    pos.z += frame->forward.vec.z * 0.0f;
    pos.x += normal.x * 0.1f;
    pos.y += normal.y * 0.1f;
    pos.z += normal.z * 0.1f;

    request.attached = 0;
    if (contact->kind == 2) {
        Object *object = contact->object;
        unsigned int surface = object->model->data->surface_flags;
        unsigned int flags = object->flags;

        if ((surface & 0x10) && (flags & 0x2E) == 0 &&
            (flags & 1) && (surface & 0x22) == 0) {
            Mat43 inverse;

            func_126A00(&inverse, &object->frame);
            func_125FE0(&pos, &inverse, &pos);
            func_125C08(&side, &inverse, &side);
            func_125C08(&normal, &inverse, &normal);
            request.attached = contact->object;
        }
    }

    request.effect = effect;
    request.params = params;
    request.pos = &pos;
    request.side = &side;
    request.normal = &normal;
    func_1DFEC0(emitter, &request, 1, 0.0f, 0.0f);
}
