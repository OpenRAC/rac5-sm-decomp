/* USA LEVEL_01.REL:0x18DCC8 and LEVEL_08.REL:0x1B5560.
 *
 * Update the LunaCutscene actor and deactivate it when it reaches the
 * last waypoint. The update dispatcher passes the unused frame delta.
 * The unbound Dayni Moon link first differs at +0x1C. Reopen with a
 * verified binding for the LunaCutscene settings record.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float turn_velocity_x;
    float turn_velocity_z;
    unsigned char idx;
} Path;

typedef struct {
    char pad00[4];
    Vec4 *tbl;
    char pad08[0xC];
    unsigned short count;
} Table;

typedef struct {
    float spring[3];
    float speed;
} Settings;

typedef struct {
    Table *table;
} Config;

typedef struct {
    char pad00[0x20];
    float dir[3];
    char pad2C[4];
    float pos[3];
    char pad3C[0x18];
    Config *config;
    Path *path;
} Object;

struct O07C670;

extern Settings D_00223BE8;
extern int func_0289B0(void);
extern int func_1CF9B0(float range, Path *path, Object *object, Table *table,
                      Settings *settings);
extern void func_07C670(struct O07C670 *object, int notify);

void func_18DCC8(Object *object, float frame_delta)
{
    Config *config = object->config;
    Path *path = object->path;

    if (func_0289B0() == 0) {
        if (func_1CF9B0(0.0f, path, object, config->table, &D_00223BE8))
            func_07C670((struct O07C670 *)object, 1);
    }
}
