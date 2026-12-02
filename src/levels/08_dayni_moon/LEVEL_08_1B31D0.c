/* Dayni Moon render callback queued with the actor as its argument.
 * Verify the registrar contract and the named auxiliary target relocation.
 */
struct Position {
    float x, y, z;
};

struct Mesh {
    char pad_00[0x38];
    float scale;
};

struct Part {
    char pad_00[4];
    struct Mesh *mesh;
    char pad_08[0x2C];
};

struct Class {
    char pad_00[4];
    struct Part *parts;
};

struct Anchor {
    char pad_00[0x34];
    float height;
};

struct Link {
    struct Anchor *anchor;
};

struct RenderObject {
    char pad_00[0x30];
    struct Position position;
    char pad_3C[4];
    struct Class *class_data;
    unsigned char part;
    char pad_45[0xF];
    struct Link *link;
};

struct AuxRT;
struct Obj;

extern struct AuxRT gRT_AuxBuffer;
extern float D_00261B08[];

extern int func_1B3030(void);
extern void func_1B3100(int restore);
extern int func_087878(struct Obj *object, unsigned int tint, float offset);
extern void func_0B05C0(void *target, int mode);
extern void func_087AF0(struct Position *position, const float *direction,
                        int intensity, float scale);

void func_1B31D0(void *argument)
{
    struct RenderObject *object = argument;
    struct Link *link = object->link;
    int restore = func_1B3030();
    struct Position position;

    position.y = link->anchor->height + 0.1f;
    position.x = object->position.x;
    position.z = object->position.z;

    if (func_087878((struct Obj *)object, 0x4F, 0.6f)) {
        func_0B05C0(&gRT_AuxBuffer, 1);
        func_087AF0(&position, D_00261B08, 0x3F,
                    object->class_data->parts[object->part].mesh->scale);
    }
    func_1B3100(restore);
}
