/* USA LEVEL_01:0x0807B0. Get the object position and apply its active profile. */
typedef struct { float x, y, z; } Point3;

typedef struct {
    char pad00[0x28];
    float height;
    float approach;
    char pad30[4];
} PositionProfile;

typedef struct {
    char pad00[4];
    PositionProfile *profiles;
    char pad08[0x34];
    unsigned char profile_count;
} PositionTable;

typedef struct {
    char pad00[0x14];
    float scale;
    char pad18[0x18];
    Point3 position;
    char pad3C[4];
    PositionTable *table;
    unsigned char profile_index;
} PositionObject;

extern void func_080750(PositionObject *object, Point3 *out);
extern char *func_0011D8(void);
extern PositionObject D_00217DC0;
extern float sqrtf(float);

void func_0807B0(PositionObject *object, Point3 *out, int approach_player, int default_height)
{
    float height;
    float approach;
    PositionObject *player;
    Point3 delta;
    float length_sq;

    func_080750(object, out);
    if (!object->table->profile_count)
        return;

    height = object->table->profiles[object->profile_index].height;
    if (height != 0.0f)
        out->y += height * object->scale;
    else if (default_height)
        out->y += object->scale * 0.5f;

    if (!approach_player)
        return;

    if (func_0011D8())
        player = (PositionObject *)func_0011D8();
    else
        player = &D_00217DC0;

    delta.x = player->position.x - object->position.x;
    delta.y = player->position.y - object->position.y;
    delta.z = player->position.z - object->position.z;
    length_sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(length_sq < 0.0000002384185791015625f)) {
        float inv_length = 1.0f / sqrtf(length_sq);
        delta.x *= inv_length;
        delta.y *= inv_length;
        delta.z *= inv_length;
    }

    approach = object->table->profiles[object->profile_index].approach;
    if (approach == 0.0f)
        approach = 1.0f;
    out->x += delta.x * approach;
    out->y += delta.y * approach;
    out->z += delta.z * approach;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 500 of 540 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Review the four-argument wrapper and record the getter's named role before changing the saved-vector lifetime.
 */
