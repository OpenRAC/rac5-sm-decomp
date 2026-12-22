/* RAC5 role
 * Symbol: func_14A088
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
 * Evidence: func_02DC20 fills one 0x90-byte command, func_02EB28 submits a
 *   run of them, and both pool ends are fields 0x1A9C and 0x1AA0 of
 *   D_001FEFF8. The radius and scale come from the 0xB0-byte model table
 *   D_0035DA3C; what the three kinds are is unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x14A088; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x14A088 */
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

extern Camera *D_001C6DC0;
extern unsigned int *D_001D7A10;
extern ClassInfo D_001EE268[];
extern Renderer D_001FEFF8;
extern Model D_0035DA3C[];

extern void *memset(void *out, int value, unsigned int size);
extern void func_02D438(DrawState *state, unsigned int first, unsigned int second, unsigned char enabled);
extern void func_02DC20(Command *command, Model *model, Matrix3 *rotation, Vec3 *position, unsigned int color, int mode, float scale);
extern void func_02EB28(int blended, Command *commands, int count, Model *model, DrawState *state, int a5, int a6);
extern void func_11E8B8(Matrix3 *out, void *unused, Matrix3 *in, float x, float y, float z);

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

    func_11E8B8(rotation, 0, &instance->transform.rotation, scale, scale, scale);
    transform.position = instance->transform.position;
    if (instance->distance < 30.0f) {
        alpha = 255;
        command = (*front)++;
    } else {
        alpha = (int)((1.0f - (instance->distance - 30.0f) * 0.2f) * 255.9f);
        command = --*back;
    }
    func_02DC20(command, model, rotation, &transform.position, color | alpha << 24, 2, 1.0f / scale);
}

void func_14A088(InstanceList *list)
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
                int kind = D_001EE268[instance->class_index].kind;
                Model *model = &D_0035DA3C[kind];

                if (IsVisible(D_001C6DC0->planes, 5, &instance->transform.position, model->radius)) {
                    if (counts[kind] == 256)
                        break;
                    visible[kind][counts[kind]++] = instance;
                }
            }
            instance++;
        } while (instance != end);
    }
    color = *D_001D7A10 & 0xFFFFFF;
    func_02D438(&state, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    for (i = 0; i != 3; i++) {
        int count = counts[i];

        if (count) {
            Command *front = D_001FEFF8.front;
            Command *back = D_001FEFF8.back;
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
            model = &D_0035DA3C[i];
            scale = model->scale;
            next = visible[i];
            last = next + count;
            do {
                Draw(*next, model, scale, color, &front, &back);
                next++;
            } while (next != last);
            first = D_001FEFF8.front;
            front_count = front - first;
            back_count = D_001FEFF8.back - back;
            D_001FEFF8.front = front;
            D_001FEFF8.back = back;
            if (front_count)
                func_02EB28(0, first, front_count, model, &state, 0, 0);
            if (back_count)
                func_02EB28(1, back, back_count, model, &state, 0, 0);
        }
    }
}
