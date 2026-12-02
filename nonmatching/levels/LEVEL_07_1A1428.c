/* USA LEVEL_07.REL 0x1A1428, 208-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 196 bytes with
 * 49 differing words, first at +0x4.
 * Recover how the original copy preserves the overwritten template translation fields and the fieldwise load order.
 */
typedef struct {
    float vec[4][4];
} Matrix;

typedef struct {
    char pad00[0x30];
    float pos[3];
} Entity;

extern Matrix D_0022CAC0;
extern char D_003AC808[];
extern char D_00223F30[];
extern void func_0734A0(Matrix *pose, void *context, void *effect);

static __inline__ void Copy4(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_1A1428(Entity *entity, float rise)
{
    Matrix pose;
    float *pos = entity->pos;

    Copy4(pose.vec[0], D_0022CAC0.vec[0]);
    Copy4(pose.vec[1], D_0022CAC0.vec[1]);
    Copy4(pose.vec[2], D_0022CAC0.vec[2]);
    Copy4(pose.vec[3], D_0022CAC0.vec[3]);
    pose.vec[3][0] = entity->pos[0];
    pose.vec[3][1] = pos[1];
    pose.vec[3][1] += rise;
    pose.vec[3][2] = pos[2];
    func_0734A0(&pose, D_003AC808, D_00223F30);
}
