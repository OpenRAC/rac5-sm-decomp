/* RAC5 role
 * Symbol: func_14CB18
 * Name: DrawVisibleInstances
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Walks all instance blocks, keeps the instances closer than 35
 *   units whose sphere lies inside the five camera planes, and sorts up to 256
 *   of them into each of three model kinds. For every kind it fills draw
 *   commands with the scaled rotation, the position and the fog color;
 *   instances beyond 30 units are faded and taken from the back end of the
 *   command pool. It then submits the opaque and the faded group.
 * Evidence: func_031088 fills one 0x90-byte command, func_031F90 submits a
 *   run of them, and both pool ends are fields 0x1A9C and 0x1AA0 of
 *   D_0021A878. The radius and scale come from the 0xB0-byte model table
 *   D_0037932C; what the three kinds are is unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x14CB18; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x14CB18 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 normal;
    float distance;
} Plane;

typedef struct {
    float m[9];
} Matrix3;

typedef struct {
    Matrix3 rotation;
    Vec3 position;
} Transform;

typedef struct {
    unsigned short id;
    unsigned short class_index;
    Transform transform;
    float distance;
    char pad_38[0x84 - 0x38];
} Instance;

typedef struct Block {
    struct Block *next;
    char pad_04[8];
    Instance *instances;
    int count;
} Block;

typedef struct {
    char pad_00[8];
    Block *first;
} InstanceList;

typedef struct {
    char pad_00[0x60];
    Plane planes[5];
} Camera;

typedef struct {
    int kind;
    char pad_04[0x28];
} ClassInfo;

typedef struct {
    char pad_00[0x10];
    float radius;
    char pad_14[0x18];
    float scale;
    char pad_30[0x80];
} Model;

typedef struct {
    char data[0x90];
} Command;

typedef struct {
    char pad_0000[0x1A9C];
    Command *front;
    Command *back;
} Renderer;

typedef struct {
    int data[8];
} DrawState;

extern Camera *D_001DFF40;
extern unsigned int *D_001F0890;
extern ClassInfo D_00206F30[];
extern Renderer D_0021A878;
extern Model D_0037932C[];

extern void *memset(void *out, int value, unsigned int size);
extern void func_0308A0(DrawState *state, unsigned int first, unsigned int second, unsigned char enabled);
extern void func_031088(Command *command, Model *model, Matrix3 *rotation, Vec3 *position, unsigned int color, int mode, float scale);
extern void func_031F90(int blended, Command *commands, int count, Model *model, DrawState *state, int a5, int a6);
extern void func_121D50(Matrix3 *out, void *unused, Matrix3 *in, float x, float y, float z);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ unsigned char IsVisible(const Plane *planes, int count, const Vec3 *position, float radius)
{
    const Plane *plane = planes;
    const Plane *end = planes + count;

    do {
        if (Dot(position, &plane->normal) + plane->distance < -radius)
            return 0;
        plane++;
    } while (plane != end);
    return 1;
}

static __inline__ void Draw(Instance *instance, Model *model, float scale, unsigned int color, Command **front, Command **back)
{
    Transform transform;
    Matrix3 *rotation = &transform.rotation;
    Command *command;
    unsigned int alpha;

    func_121D50(rotation, 0, &instance->transform.rotation, scale, scale, scale);
    transform.position = instance->transform.position;
    if (instance->distance < 30.0f) {
        alpha = 255;
        command = (*front)++;
    } else {
        alpha = (int)((1.0f - (instance->distance - 30.0f) * 0.2f) * 255.9f);
        command = --*back;
    }
    func_031088(command, model, rotation, &transform.position, color | alpha << 24, 2, 1.0f / scale);
}

void func_14CB18(InstanceList *list)
{
    Instance *visible[3][256];
    int counts[3];
    DrawState state;
    Block *block;
    unsigned int color;
    int i;

    memset(counts, 0, sizeof(counts));
    for (block = list->first; block; block = block->next) {
        Instance *instance = block->instances;
        Instance *end = instance + block->count;

        do {
            if (instance->distance < 35.0f) {
                int kind = D_00206F30[instance->class_index].kind;
                Model *model = &D_0037932C[kind];

                if (IsVisible(D_001DFF40->planes, 5, &instance->transform.position, model->radius)) {
                    if (counts[kind] == 256)
                        break;
                    visible[kind][counts[kind]++] = instance;
                }
            }
            instance++;
        } while (instance != end);
    }
    color = *D_001F0890 & 0xFFFFFF;
    func_0308A0(&state, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    for (i = 0; i != 3; i++) {
        int count = counts[i];

        if (count) {
            Command *front = D_0021A878.front;
            Command *back = D_0021A878.back;
            int room = back - front;
            Model *model;
            Instance **next;
            Instance **last;
            float scale;
            int front_count;
            int back_count;
            Command *first;

            if (count > room) {
                if (room == 0)
                    break;
                count = room;
            }
            model = &D_0037932C[i];
            scale = model->scale;
            next = visible[i];
            last = next + count;
            do {
                Draw(*next, model, scale, color, &front, &back);
                next++;
            } while (next != last);
            first = D_0021A878.front;
            front_count = front - first;
            back_count = D_0021A878.back - back;
            D_0021A878.front = front;
            D_0021A878.back = back;
            if (front_count)
                func_031F90(0, first, front_count, model, &state, 0, 0);
            if (back_count)
                func_031F90(1, back, back_count, model, &state, 0, 0);
        }
    }
}
