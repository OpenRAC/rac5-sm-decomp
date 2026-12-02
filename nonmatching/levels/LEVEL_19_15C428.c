/* Emits particles after a two-attempt distance check.
 * USA LEVEL_19.REL at 0x15C428. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_19.REL at 0x15C428, 320/324 bytes, 65 differing words, first at
 * +0x0.
 * The helper writes squared distance to the provided slot. Reopen with the
 * frame layout of the distance and position locals and the ordering of the
 * six floating-point arguments.
 */
typedef struct B12 { float x, y, z; } B12;

typedef struct {
    char pad0[0xC];
    unsigned char color;
} State;

typedef struct Obj {
    char pad0[0x30];
    B12 position;
    char pad3C[0x1C];
    State *state;
} Obj;

extern int D_001A55C4;
extern unsigned int D_001BF004;
extern int D_001D6360[];
extern Obj *func_113038(float *position, float *distance);
extern void func_08DC78(B12 *position, unsigned int flags, int color, int index,
                        float x, float y, float low, float high, float s2, float s3);

void func_15C428(void *value)
{
    Obj *object = value;
    State *state = object->state;
    unsigned int i;
    int near = 0;

    for (i = 0; i < 2; ++i) {
        float distance = 10000.0f;
        func_113038(&object->position.x, &distance);
        if (distance <= 625.0f) {
            near = 1;
            break;
        }
    }
    if (near) {
        B12 position = object->position;
        float low = (float)state->color * 0.1f;
        position.y += 3.5f;
        D_001A55C4 = -1;
        func_08DC78(&position, D_001BF004, D_001D6360[state->color], 0,
                    0.75f, 0.75f, low, low + 0.1f, 0.0f, 1.0f);
    }
}
