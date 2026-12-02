/* LEVEL_15.REL USA 0x135B18.
 * Isolated pinned route, GNU EE assembler. 404/396 linked bytes, 97 unequal words, first +0x0.
 * Confirm the allocator and finish wrapper contracts and the shared transform and draw record layout before revisiting the frame.
 */
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    float values[12];
} Matrix;

typedef struct {
    char pad00[0x30];
    Vector previous[2];
    Vector current[2];
    char pad60[8];
} Pose;

typedef struct {
    Matrix transform;
    char pad30[0x30];
    Pose pose;
} DrawRecord;

typedef struct {
    void *object;
    char pad04[0x200];
    DrawRecord records[2];
} State;

typedef struct {
    char pad00[8];
    float value;
    float scale;
    unsigned char data[1];
} DrawSettings;

extern State D_002F4F88;
extern DrawSettings D_0015E030;
extern void *func_13ECD8(int count);
extern void func_0E9728(Matrix *out, void *object);
extern void func_0EC3A0(Matrix *out, Matrix *left, Matrix *right);
extern void func_13EB68(Pose *pose, DrawSettings *settings, float time);
extern void *func_0D0728(void *buffer, Pose *pose, unsigned char *data, int count,
                         float *x, float *y, float *z, Vector *position, float range);
extern void func_13ECF8(char *record, int count);

void func_135B18(void)
{
    void *buffer = func_13ECD8(2);
    unsigned int i;
    Matrix world;
    Matrix pose;

    if (buffer == 0)
        return;

    for (i = 0; i < 2; i++) {
        DrawRecord *record = &D_002F4F88.records[i];
        Pose *current = &record->pose;

        func_0E9728(&world, D_002F4F88.object);
        func_0EC3A0(&pose, &record->transform, &world);
        current->previous[0].x = current->current[0].x;
        current->previous[0].y = current->current[0].y;
        current->previous[0].z = current->current[0].z;
        current->previous[1].x = current->current[1].x;
        current->previous[1].y = current->current[1].y;
        current->previous[1].z = current->current[1].z;
        current->current[0].x = pose.values[9];
        current->current[0].y = pose.values[10];
        current->current[0].z = pose.values[11];
        current->current[1].x = pose.values[6];
        current->current[1].y = pose.values[7];
        current->current[1].z = pose.values[8];
        func_13EB68(current, &D_0015E030, 0.0f);
        buffer = func_0D0728(buffer, current, D_0015E030.data, 2,
                             &pose.values[0], &pose.values[3], &pose.values[6],
                             &current->current[0], D_0015E030.value + D_0015E030.scale * 0.0f);
    }
    func_13ECF8((char *)&D_0015E030, 2);
}
