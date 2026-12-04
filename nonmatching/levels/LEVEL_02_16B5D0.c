/* USA LEVEL_02.REL 0x16B5D0, 404-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 396 bytes, 84 differing words, first at +0x0.
 * Entry/frame and float lifetimes differ. The rand, cosf and sinf named
 * call relocations pass at all three retail sites.
 * To reopen, revisit the original random-angle vector helper and its
 * live registers while preserving the three named call sites.
 */

typedef struct {
    float x, y, z;
} Position;

typedef struct {
    char pad[0x29];
    unsigned char count;
} Control;

typedef struct {
    char pad[0x54];
    Control *control;
    unsigned char *data;
} Parent;

typedef struct {
    char pad[0x14];
    Parent *parent;
    char gap[0x34];
    unsigned char key;
    char gap2[0xe];
    unsigned char position;
} State;

typedef struct {
    char pad[0x30];
    Position position;
    char gap[0x18];
    State *state;
} Object;

extern int func_034758(void *path, float *pos);
extern int func_034730(int path, int pos, int key);
extern int func_014AA0(int pos, int out, int flags, float scale);
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);

void func_16B5D0(void *record, void *reference)
{
    Object *object = record;
    Object *other = reference;
    State *state = object->state;
    Parent *parent = state->parent;
    unsigned int count = parent->control->count;
    unsigned char *table = parent->data + 0x6a8;
    void *path = (char *)state + 0x20;
    unsigned int key = func_034758(path, &other->position.x);
    float turns = rand() * 4.656612873077393e-10f;
    float angle = (turns + turns) * 3.1415927410125732f;
    float x = cosf(angle);
    float z = sinf(angle);
    unsigned char i;

    object->position.x = other->position.x + x * 0.8f;
    object->position.y = other->position.y + 0.0f;
    object->position.z = other->position.z + z * 0.8f;
    func_014AA0((int)&object->position, 0, 1, 0.5f);

    for (i = 1; i < count && table[i] <= key; i++)
        state->position = i;
    state->key = key;
    func_034730((int)path, (int)&object->position, key);
}
