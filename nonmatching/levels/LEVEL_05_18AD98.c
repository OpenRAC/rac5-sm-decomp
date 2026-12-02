/* USA LEVEL_05.REL:0x18AD98. Updates the Lvl05Secret trigger.
 * Measured pinned at 872 of 884 bytes, with 212 differing words from +0x4.
 * Revisit the phase lifetimes across the camera handoff and item traversal.
 */
typedef struct {
    char pad_00[0x24];
    unsigned int id_24;
} Model;

typedef struct Object Object;
typedef struct Volume Volume;

typedef struct {
    Object *sequence_00;
    Object *destination_04;
    Volume *trigger_08;
    Object *door_0C;
} Params;

typedef struct {
    Object *items_000[72];
    unsigned int count_120;
} Items;

struct Object {
    char pad_00[0x20];
    float forward_20[4];
    float pos_30[4];
    Model *model_40;
    unsigned char pad_44;
    unsigned char mode_45;
    unsigned char phase_46;
    char pad_47[0x0D];
    Params *params_54;
    Items *items_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct {
    float right_00[4];
    float up_10[4];
    float forward_20[4];
    float pos_30[4];
    char pad_40[0x1C0];
    float direction_200[4];
    float target_210[4];
} Camera;

extern Camera D_00220E40;
extern unsigned char D_001F78D4;
extern char D_002115B8[];
extern void func_079CF8(void *obj, int flag);
extern int func_082088(Volume *volume, const float *point);
extern void func_0B21F8(char *msg, int id, unsigned int duration);
extern unsigned int func_0857A0(void);
extern void func_0A45C0(int index, unsigned int value, unsigned char first,
                        unsigned char second, unsigned char third, int extra);
extern int func_0A45F8(int index);
extern void func_037E10(float *forward, Camera *cam);
extern void func_153090(void *item);
extern void func_154930(void *item);
extern void func_017980(int bit, int enable);

void func_18AD98(Object *object, float step)
{
    Params *params = object->params_54;
    Items *items = object->items_58;
    unsigned int i;
    unsigned int id;
    float dx;
    float dz;

    if (object->mode_45 == 0) {
        if (object->phase_46 == 0) {
            for (i = 0; i < items->count_120; ++i) {
                items->items_000[i]->flags_64 |= 0x20;
            }
            object->phase_46 = 1;
        }
        if (object->phase_46 == 1) {
            if (params->door_0C->mode_45 != 0) {
                func_079CF8(object, 1);
            }
            if (func_082088(params->trigger_08, D_00220E40.pos_30)) {
                object->timer_70 += 0.033333335f;
            }
            if (object->timer_70 >= 60.0f) {
                func_0B21F8(D_002115B8, -108, 0xFFFFFFFFu);
                object->phase_46 = 2;
            }
        }
        if ((params->sequence_00->flags_64 & 0x200000) && func_0857A0()) {
            params->door_0C->flags_64 |= 0x10;
        }
        if (params->sequence_00->flags_64 & 1) {
            return;
        }
        func_0A45C0(0, 0xFFFFFFFFu, 0x20, 0x20, 3, 0);
        if (!func_0A45F8(0)) {
            return;
        }
        D_00220E40.pos_30[0] = object->pos_30[0];
        D_00220E40.pos_30[1] = object->pos_30[1];
        D_00220E40.pos_30[2] = object->pos_30[2];
        func_037E10(object->forward_20, 0);
        D_001F78D4 = 1;
        object->phase_46 = 0;
        for (i = 0; i < items->count_120; ++i) {
            items->items_000[i]->flags_64 &= ~0x20u;
            items->items_000[i]->flags_64 &= ~0x10u;
        }
        object->mode_45 = 1;
    } else if (object->mode_45 == 1) {
        if (object->phase_46 == 0) {
            for (i = 0; i < items->count_120; ++i) {
                id = items->items_000[i]->model_40->id_24;
                if (id == 0x114CD815u) {
                    func_153090(items->items_000[i]);
                } else if (id == 0x4109ABC7u) {
                    func_154930(items->items_000[i]);
                }
            }
            object->phase_46 = 1;
        }
        for (i = 0; i < 15; ++i) {
            func_017980((unsigned char)i, 0);
        }
        dz = params->destination_04->pos_30[2] - D_00220E40.pos_30[2];
        dx = params->destination_04->pos_30[0] - D_00220E40.pos_30[0];
        if (dx * dx + dz * dz < 5.0f) {
            params->door_0C->flags_64 &= ~0x10u;
            func_079CF8(object, 1);
        }
    }
}
