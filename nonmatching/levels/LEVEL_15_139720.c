/* LEVEL_15:0x139720 retained candidate.
 * GNU EE trial emits 916 of 920 bytes in both levels. The first difference
 * is the branch span at +0x148. The ordinary and division-padded profiles
 * emit zero and two pre-division nops respectively. Reopen when the
 * single-nop scheduling rule is established on comparable tuning bodies.
 */
/* LEVEL_15/21:0x139720. Applies the Maxi grid tuning record after the
 * initializer has copied its owned blocks.
 */
typedef struct Obj139AB8 Obj139AB8;

typedef struct {
    unsigned char pad[0x54];
    unsigned char *tuning;
} MaxiGridObject;

extern void func_139680(float *output, float *input, float factor);
extern void func_1396C0(float *output, float *input, float factor);
extern void func_139650(int *output, int *input);
extern void func_139670(unsigned char *output, const unsigned char *input);
extern int func_022148(void);
extern void func_10E858(void *part, char *settings);

#define FLOAT_FIELD(record, offset) (*(float *)((unsigned char *)(record) + (offset)))
#define INT_FIELD(record, offset) (*(int *)((unsigned char *)(record) + (offset)))
#define COPY_FLOAT(output, out_offset, input, in_offset, factor) \
    func_139680(&FLOAT_FIELD(output, out_offset), &FLOAT_FIELD(input, in_offset), factor)
#define COPY_VEC(output, out_offset, input, in_offset, factor) \
    func_1396C0(&FLOAT_FIELD(output, out_offset), &FLOAT_FIELD(input, in_offset), factor)
#define COPY_INT(output, out_offset, input, in_offset) \
    func_139650(&INT_FIELD(output, out_offset), &INT_FIELD(input, in_offset))

void func_139720(void *object, Obj139AB8 *grid)
{
    unsigned char *tuning = ((MaxiGridObject *)object)->tuning;
    unsigned char *part = *(unsigned char **)((unsigned char *)grid + 0x28);
    int *counts = *(int **)((unsigned char *)grid + 0x04);
    char *settings = *(char **)((unsigned char *)grid + 0x2c);
    unsigned char *part_tuning = *(unsigned char **)part;
    unsigned char alternate;
    const float degrees = 0.0174532924f;
    const float frames_to_seconds = 0.0333333351f;
    const float frame_squared_scale = 0.00111111125f;

    COPY_VEC(grid, 0x14, tuning, 0x18, 1.0f);
    COPY_FLOAT(grid, 0x24, tuning, 0x08, 30.0f);
    COPY_VEC(grid, 0x34, tuning, 0x24, -1.0f);
    COPY_VEC(grid, 0x54, tuning, 0x24, 1.0f);
    COPY_FLOAT(grid, 0x60, tuning, 0x14, 30.0f);
    COPY_FLOAT(grid, 0x64, tuning, 0x0c, 30.0f);
    COPY_FLOAT(grid, 0x70, tuning, 0x38, degrees);
    COPY_FLOAT(grid, 0x74, tuning, 0x3c, degrees);
    COPY_FLOAT(grid, 0x78, tuning, 0x40, degrees);
    COPY_VEC(grid, 0x7c, tuning, 0x44, 1.0f);
    COPY_FLOAT(grid, 0x90, tuning, 0x10, 30.0f);
    func_139650(&counts[0], &INT_FIELD(tuning, 0x30));
    func_139650(&counts[1], &INT_FIELD(tuning, 0x34));

    if ((unsigned char)func_022148()) {
        counts[0] = counts[0] * 3 / 2;
        counts[1] = counts[1] * 3 / 2;
        FLOAT_FIELD(grid, 0x90) /= 1.5f;
    }

    COPY_FLOAT(part_tuning, 0x04, tuning, 0x78, degrees);
    COPY_FLOAT(part_tuning, 0x08, tuning, 0x7c, degrees);
    COPY_FLOAT(part_tuning, 0x0c, tuning, 0x80, degrees);
    COPY_VEC(part_tuning, 0x10, tuning, 0x6c, 1.0f);

    COPY_INT(settings, 0x58, tuning, 0x50);
    COPY_FLOAT(settings, 0x60, tuning, 0x54, 30.0f);
    COPY_FLOAT(settings, 0x5c, tuning, 0x58, 30.0f);
    COPY_INT(settings, 0x64, tuning, 0x5c);
    COPY_FLOAT(settings, 0x6c, tuning, 0x60, 30.0f);
    COPY_FLOAT(settings, 0x68, tuning, 0x64, 30.0f);
    COPY_FLOAT(settings, 0x74, tuning, 0x68, 30.0f);
    INT_FIELD(settings, 0x70) = INT_FIELD(settings, 0x64);
    FLOAT_FIELD(settings, 0x78) = FLOAT_FIELD(settings, 0x6c);
    COPY_FLOAT(settings, 0x04, tuning, 0x04, 1.0f);
    COPY_FLOAT(settings, 0x0c, tuning, 0x84, frames_to_seconds);
    COPY_FLOAT(settings, 0x10, tuning, 0x88, frame_squared_scale);

    func_139670(&alternate, tuning + 0x8c);
    if (alternate) {
        INT_FIELD(settings, 0x08) = 2;
        COPY_FLOAT(settings, 0x34, tuning, 0x90, frames_to_seconds);
        COPY_FLOAT(settings, 0x38, tuning, 0x94, frame_squared_scale);
        COPY_VEC(settings, 0x40, tuning, 0xa0, 1.0f);
    } else {
        INT_FIELD(settings, 0x08) = 1;
        COPY_FLOAT(settings, 0x14, tuning, 0x90, frames_to_seconds);
        COPY_FLOAT(settings, 0x18, tuning, 0x94, frame_squared_scale);
        COPY_FLOAT(settings, 0x1c, tuning, 0x98, degrees);
        COPY_FLOAT(settings, 0x20, tuning, 0x9c, degrees);
    }

    COPY_FLOAT(settings, 0x50, tuning, 0xac, 30.0f);
    func_10E858(part, settings);
}
