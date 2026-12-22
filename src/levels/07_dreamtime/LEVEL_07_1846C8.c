/* RAC5 role
 * Symbol: func_1846C8
 * Name: DrawSparks
 * Kind: descriptive
 * Subsystem: Effects / Model batches
 * Confidence: medium
 * Behavior: Adds a model record to the shared pool D_002489F8 for every
 *   spark of the emitter that lies within 128 units of the camera and passes
 *   the visibility test. Each spark is drawn a little higher than its stored
 *   position and its colour moves from the world colour in D_0021B090 towards
 *   red, both in proportion to its age. It stops filling at the pool's limit,
 *   then advances the pool and draws the new records with one material.
 * Evidence: The distance is measured to the position at 0x30 of the object
 *   returned by func_0011C8 and compared with 128 squared. func_07D5A8
 *   receives the position and radius and its result is passed on to
 *   func_034DB0, and func_035CB8 receives the first record and the count; the
 *   effect's name in the game is still unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1846C8; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1846C8 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    V3 rows[3];
} Mat3;

typedef struct {
    Mat3 axes;
    V3 position;
    float radius;
    char pad34[4];
    float age;
    char pad3C[4];
    float inverse_scale;
} Spark;

typedef struct Block {
    struct Block *next;
    char pad04[8];
    Spark *sparks;
    int count;
} Block;

typedef struct {
    char pad00[8];
    Block *blocks;
    char pad0C[0x10];
    char model[4];
} Emitter;

typedef struct {
    char pad00[0x30];
    V3 position;
} Camera;

typedef struct {
    char data[0x90];
} ModelRecord;

typedef struct {
    char pad0000[0x1A9C];
    ModelRecord *next;
    ModelRecord *limit;
} RecordPool;

typedef struct {
    char data[0x20];
} Material;

extern unsigned int *D_0021B090;
extern RecordPool D_002489F8;

extern unsigned int func_0011C8(void);
extern int func_07D5A8(V3 *center, float radius);
extern void func_034DB0(ModelRecord *record, char *model, Mat3 *axes, V3 *position, int color, int clip, float inverse_scale);
extern void func_0345C8(Material *material, unsigned int first, unsigned int second, unsigned char state);
extern void func_0345B0(Material *material);
extern void func_035CB8(int pass, ModelRecord *records, int count, char *model, Material *material, int a5, int a6);

static __inline__ float DistanceSquared(V3 *a, V3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int PackColor(int red, int green, int blue)
{
    unsigned int low = (green << 8) | 0xFF000000;

    return ((blue << 16) | low) | red;
}

void func_1846C8(Emitter *emitter)
{
    V3 position;
    Camera *camera = (Camera *)func_0011C8();
    unsigned int color = *D_0021B090;
    float red = color & 0xFF;
    float red_step = (255.0f - red) * 0.5f;
    float green = (color >> 8) & 0xFF;
    float green_step = (0.0f - green) * 0.5f;
    float blue = (color >> 16) & 0xFF;
    float blue_step = (0.0f - blue) * 0.5f;
    ModelRecord *first = D_002489F8.next;
    ModelRecord *limit = first + (D_002489F8.limit - first);
    ModelRecord *record = first;
    Block *block;
    int used;

    if (record >= limit)
        return;
    for (block = emitter->blocks; block != 0; block = block->next) {
        Spark *spark = block->sparks;
        Spark *last = spark + block->count;

        for (; spark != last; spark++) {
            float age;
            int clip;

            if (DistanceSquared(&camera->position, &spark->position) > 16384.0f)
                continue;
            age = spark->age + 1.0f;
            position.x = spark->position.x;
            position.y = spark->position.y + age * 0.1f;
            position.z = spark->position.z;
            clip = func_07D5A8(&position, spark->radius);
            if (clip != 0) {
                func_034DB0(record, emitter->model, &spark->axes, &position,
                            PackColor(red + red_step * age, green + green_step * age, blue + blue_step * age),
                            clip, spark->inverse_scale);
                record++;
                if (record == limit)
                    break;
            }
        }
    }
    used = record - first;
    D_002489F8.next += used;
    if (used > 0) {
        Material material;

        func_0345C8(&material, 0xFFFFFFFF, 0xFFFFFFFF, 1);
        func_0345B0(&material);
        func_035CB8(0, first, used, emitter->model, &material, 0, 0);
    }
}
