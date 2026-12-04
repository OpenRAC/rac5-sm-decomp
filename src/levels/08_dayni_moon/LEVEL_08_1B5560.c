/* Follow the Luna cutscene path and release the actor at its final waypoint. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    char sub[4];
    unsigned char idx;
} Path;

typedef struct {
    char pad00[4];
    Vec4 *tbl;
    char pad08[0xC];
    unsigned short count;
} Table;

typedef struct {
    char pad00[0xC];
    float speed;
} Rec;

typedef struct {
    char pad00[0x20];
    float dir[3];
    char pad2C[4];
    float pos[3];
} Obj;

typedef struct {
    Table *table;
} Config;

typedef struct {
    Obj waypoint_object;
    char pad3C[0x18];
    Config *config;
    Path *path;
} CutsceneActor;

struct O07C670;

extern Rec D_0026FE38;
extern int func_028F28(void);
extern int func_20C070(float range, Path *p, Obj *o, Table *t, Rec *rec);
extern void func_0845F8(struct O07C670 *o, int notify);

void func_1B5560(CutsceneActor *actor, float frame_delta)
{
    Config *config = actor->config;
    Path *path = actor->path;

    if (func_028F28() == 0) {
        if (func_20C070(0.0f, path, &actor->waypoint_object, config->table, &D_0026FE38))
            func_0845F8((struct O07C670 *)actor, 1);
    }
}
