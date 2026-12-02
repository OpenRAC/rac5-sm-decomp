/* USA LEVEL_01.REL at 0x151D40. Retained C candidate.
 * Pinned link: 396 of 392 bytes, 81 differing words, first at +0x1C.
 * Reopen when this check is possible. Identify the grid table and recover the random and floor call lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short state;
    char pad_02[2];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    char pad_34[0x14];
    float mirror;
    unsigned int phase;
    int column;
    int row;
    unsigned int serial;
} Effect;

typedef struct {
    char pad_00[0x240];
    unsigned int next_serial;
    char pad_244[0x1A5C];
    int columns;
    int rows;
    char pad_1CA8[4];
    Vec3 origin;
} EffectGrid;

extern EffectGrid D_00391B98;
extern int rand(void);
extern float floorf(float);
extern void *memset(void *ptr, int value, unsigned int size);
extern void func_1270A0(Vec3 *right, Vec3 *up, Vec3 *forward,
                        Vec3 *reference, Vec3 *alternate);

void func_151D40(Effect *effect, float sine, float cosine, Vec3 *ref, Vec3 *alt)
{
    Vec3 forward;
    int column;
    int row;
    int max_column;
    int max_row;

    effect->state = 2;
    memset(&forward, 0, sizeof(forward));
    forward.x = sine;
    forward.z = cosine;
    func_1270A0(&effect->right, &effect->up, &forward, ref, alt);
    effect->forward.x = forward.x;
    effect->forward.y = forward.y;
    effect->forward.z = forward.z;
    effect->mirror = floorf((float)rand() * 4.656612873077392578125e-10f + 0.5f) * 2.0f - 1.0f;
    effect->phase = (unsigned int)rand() % 352;
    effect->serial = D_00391B98.next_serial++;
    column = (int)((effect->position.x - D_00391B98.origin.x) * 0.0625f);
    row = (int)((effect->position.z - D_00391B98.origin.z) * 0.0625f);
    max_column = D_00391B98.columns - 1;
    max_row = D_00391B98.rows - 1;
    column = column < max_column ? column : max_column;
    effect->column = column < 0 ? 0 : column;
    row = row < max_row ? row : max_row;
    effect->row = row < 0 ? 0 : row;
}
