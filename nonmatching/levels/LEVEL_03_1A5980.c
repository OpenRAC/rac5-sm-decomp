/* USA LEVEL_03.REL:0x1A5980. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 296/304 bytes, 73 differing words, first at
 * +0x8. Recover the held sound/effect table base and reconcile the 039E80
 * wrapper's forwarded float before retrying scheduling.
 */
typedef struct {
    float xyz[3];
} Vec3;

typedef struct Shape Shape;
typedef struct Box Box;

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *items;
} ShapeList;

typedef struct {
    char pad00[0x10];
    ShapeList *shapes;
    Box *box;
    char pad18[0x1C];
} Record;

typedef struct {
    char pad00[4];
    Record *records;
} Config;

typedef struct {
    float matrix[16];
    Config *config;
    unsigned char index;
} Query;

typedef struct {
    char pad00[0x10];
    char *record;
} Info;

typedef struct {
    char pad00[0x10];
    Vec3 forward;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[0x18];
    Info *info;
} Obj;

typedef struct {
    char pad00[4];
    float scale;
    char pad08[8];
} EffectEntry;

extern Query *D_0025055C;
extern int D_002336F0;
extern EffectEntry D_00232D00[];
extern int func_01F118(float radius, Vec3 *pos, Shape *items, int count, float *matrix);
extern int func_111788(float scale, float *pos, Box *box, float *matrix);
extern int func_028170(void);
extern void func_039E80(long long group, long long kind, long long pos,
                        long long flags, long long obj, float scale);
extern void func_1A20A0(char *record);
extern void func_1A4B98(Obj *obj, unsigned int mode);

void func_1A5980(Obj *obj)
{
    Vec3 pos;
    Info *info = obj->info;
    Query *query = D_0025055C;
    Record *rec;
    unsigned char hit;

    pos.xyz[0] = obj->pos.xyz[0] + obj->forward.xyz[0];
    pos.xyz[1] = obj->pos.xyz[1] + obj->forward.xyz[1];
    pos.xyz[2] = obj->pos.xyz[2] + obj->forward.xyz[2];
    rec = &query->config->records[query->index];

    if (rec->shapes != 0)
        hit = func_01F118(0.5f, &pos, rec->shapes->items, rec->shapes->count, query->matrix);
    else
        hit = func_111788(0.5f, pos.xyz, rec->box, query->matrix);

    if (hit) {
        int index = func_028170();
        float scale = D_00232D00[(D_002336F0 - 1) * 4 + index + 2].scale;
        func_039E80(2, 2, (int)&obj->pos, 0, (int)obj, scale);
        func_1A20A0(info->record);
        func_1A4B98(obj, 9);
    }
}
