/* LEVEL_15:0x128050. Builds render records for the visible group chain. */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad_00[4];
    float size;
    char pad_08[0x3C];
    Vec3 position;
    char pad_50[0x24];
    char geometry[0x30];
} Item;

typedef struct Group Group;
struct Group {
    Group *next;
    char pad_04[8];
    Item *items;
    int count;
};

typedef struct {
    char pad_00[0xC];
    int material;
    float size, first, second;
} Config;

typedef struct {
    char pad_00[8];
    Group *group;
    char pad_0C[0xD8];
    Config *config;
} Actor;

typedef struct {
    int pad_00;
    unsigned int key;
    char shape[0x98];
} Material;

typedef struct {
    char data[0x30];
} Vertex;

extern float D_002F3D98[];
extern Material D_0015B598[];
extern int D_00144080;
extern float sqrtf(float);
extern int func_0D10D8(int count, int size);
extern int func_07D2C0(int context, int alternate);
extern Vertex *func_0D12F0(Vertex *out, char *geometry, char *shape,
                           int count, const Vec3 *position, int flags, int context,
                           float size, float first, float second);
extern void func_0D1170(int amount, int key);

void func_128050(Actor *actor)
{
    Group *group;
    Config *config = actor->config;

    for (group = actor->group; group != 0; group = group->next) {
        Item *item = group->items;
        Item *end = item + group->count;

        for (; item != end; ++item) {
            Vec3 delta, direction, position;
            float length2, half_size;
            Material *material;
            unsigned int key;
            Vertex *out;
            float size, first, second;

            delta.x = item->position.x - D_002F3D98[9];
            delta.y = item->position.y - D_002F3D98[10];
            delta.z = item->position.z - D_002F3D98[11];
            length2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (length2 < 2.3841858e-7f) {
                direction.x = D_002F3D98[6];
                direction.y = D_002F3D98[7];
                direction.z = D_002F3D98[8];
            } else {
                float inv = 1.0f / sqrtf(length2);
                direction.x = inv * delta.x;
                direction.z = inv * delta.z;
                direction.y = inv * delta.y;
            }
            half_size = item->size * 0.5f;
            position.x = item->position.x + direction.x * half_size;
            position.y = item->position.y + direction.y * half_size;
            position.z = item->position.z + direction.z * half_size;

            material = &D_0015B598[config->material];
            key = material->key;
            size = item->size * config->size;
            first = config->first;
            second = config->second;
            out = (Vertex *)func_0D10D8(1, 2);
            if (out != 0) {
                int context = func_07D2C0(D_00144080, key + 0x60000000u < 0x20000000u);
                int count = func_0D12F0(out, item->geometry, material->shape, 2, &position, 0,
                                         context, size, first, second) - out;
                if (count != 0)
                    func_0D1170(count, key);
            }
        }
    }
}

/* gnu-ee-trial-divpad, 2 linked USA placements. 660/716 bytes, 173 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Confirm the descriptor dispatcher and recover the local output lifetime spanning allocation and 0D12F0.
 */
