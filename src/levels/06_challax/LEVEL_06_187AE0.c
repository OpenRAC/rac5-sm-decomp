/* RAC5 role
 * Symbol: func_187AE0
 * Name: RestartCarrierEffects
 * Kind: inferred
 * Subsystem: Actors / Carrier effects
 * Confidence: medium
 * Behavior: Makes sure that an object has its three trails and its glow, and
 *   sets their colors, sizes and speeds; other colors are used while the
 *   object holds a target. It returns 0 when one of them cannot be created. It
 *   then clears two words of the animation record. With the second argument
 *   zero it starts animation 6 together with its blend layer, otherwise
 *   animation 17, and it returns 1.
 * Evidence: func_08C818 and func_08C5D8 create effect records for three
 *   texture ids and are only called for empty slots. The caller passes 1 after
 *   it has released the object at offset 0x44 of the settings. func_082798
 *   selects an animation and func_084CB0 the clip of the blend layer. The
 *   class of the object is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x187AE0; one complete USA placement
 */

/* LEVEL_06.REL:0x187AE0 */
typedef struct {
    int time;
    unsigned char field04;
    unsigned char field05;
    char pad06[2];
    unsigned int color;
    char pad0C[0xC];
    float field18;
    unsigned int color2;
    char pad20[0xC];
    float field2C;
} Trail;

typedef struct {
    int time;
    unsigned char field04;
    char pad05[3];
    unsigned int color;
    char pad0C[0xC];
    int field18;
} Glow;

typedef struct {
    char pad00[0x1C];
    int field1C;
    char pad20[0x10];
    int field30;
    int field34;
    char pad38[0x74];
    char pose[1];
} Skeleton;

typedef struct {
    char pad00[8];
    char *current;
    char pad0C[4];
} Blend;

typedef struct {
    char pad00[0x18];
    char anim[0x6C];
    Blend blend;
    Trail *trail94;
    Trail *trail98;
    Trail *trail9C;
    Glow *glowA0;
    char padA4[0x36];
    unsigned char fieldDA;
} Data;

typedef struct {
    char *frames;
} Track;

typedef struct {
    char pad00[8];
    Track *tracks;
    char pad0C[0x28];
} Clip;

typedef struct {
    int field00;
    Clip *clips;
} Class;

typedef struct {
    char pad00[0x44];
    struct Object *held;
} Settings;

typedef struct {
    char pad00[0x40];
    Class *type;
    unsigned char clip;
    char pad45[3];
    Skeleton *skeleton;
    char pad4C[8];
    Settings *settings;
    Data *data;
} Object;

extern unsigned short D_00284B74;
extern unsigned short D_00284BD4;
extern unsigned short D_00284B5C;

extern Trail *func_08C818(int a, int b, unsigned int id, int c, int d);
extern Glow *func_08C5D8(int a, int b, unsigned short id, int c, int d);
extern int func_084C58(Skeleton *skeleton, Blend *blend);
extern void func_082798(char *anim, unsigned char id, unsigned char mode);
extern void func_084CB0(Blend *blend, int id);
extern int func_082A28(char *frame, char *pose);
extern void func_084CD8(Blend *blend, char *pose, float x, float y);
extern void func_081870(char *a, int b, float x);
extern int func_084C18(Skeleton *skeleton, Blend *blend);
extern int func_084BE0(Skeleton *skeleton, char *anim);

static __inline__ Trail *GetLongTrail(Trail *effect)
{
    if (effect != 0)
        return effect;
    return func_08C818(0, 1, D_00284B74, 1, 1);
}

static __inline__ Trail *GetShortTrail(Trail *effect)
{
    if (effect != 0)
        return effect;
    return func_08C818(0, 1, D_00284B5C, 1, 0);
}

static __inline__ Glow *GetGlow(Glow *effect)
{
    if (effect != 0)
        return effect;
    return func_08C5D8(0, 1, D_00284BD4, 1, 0);
}

int func_187AE0(Object *object, int resume)
{
    Data *data = object->data;
    unsigned int color0;
    unsigned int color1;
    unsigned int color2;
    unsigned int color3;
    Trail *trail;
    Glow *glow;

    if (object->settings->held != 0) {
        color0 = 0xFFFFFFFF;
        color1 = 0xFFFF0000;
        color3 = 0xFFFFFFFF;
        color2 = 0x0FFFF000;
    } else {
        color0 = 0xFFFFFFFF;
        color1 = 0xFF0000FF;
        color3 = 0x55FFFFFF;
        color2 = 0xFF0000FF;
    }

    trail = GetLongTrail(data->trail94);
    if (trail == 0)
        return 0;
    trail->field05 = 1;
    trail->color = color0;
    trail->color2 = color0;
    trail->field18 = 0.05000000074505806f;
    trail->field2C = 0.02500000037252903f;
    trail->time = 0;
    data->trail94 = trail;

    trail = GetLongTrail(data->trail98);
    if (trail == 0)
        return 0;
    trail->field05 = 1;
    trail->color = color1;
    trail->color2 = color1;
    trail->field18 = 0.10000000149011612f;
    trail->field2C = 0.05000000074505806f;
    trail->time = 0;
    data->trail98 = trail;

    glow = GetGlow(data->glowA0);
    if (glow == 0)
        return 0;
    glow->field04 = 1;
    glow->color = color2;
    glow->time = 0;
    glow->field18 = 0;
    data->glowA0 = glow;

    trail = GetShortTrail(data->trail9C);
    if (trail == 0)
        return 0;
    trail->field05 = 1;
    trail->color = color3;
    trail->color2 = color3;
    trail->time = 0;
    data->trail9C = trail;

    if (object->skeleton->field1C != 0)
        func_084C58(object->skeleton, &data->blend);
    if (object->skeleton->field30 != 0) {
        object->skeleton->field30 = 0;
        object->skeleton->field34 = 0;
    }

    if (resume == 0) {
        func_082798(data->anim, 6, 1);
        func_084CB0(&data->blend, 6);
        func_082A28(object->type->clips[object->clip].tracks->frames + 0x1C0, object->skeleton->pose);
        func_084CD8(&data->blend, object->skeleton->pose, 0.0f, 0.0f);
        func_081870(data->blend.current + 0x14, 0, 0.0f);
        func_084C18(object->skeleton, &data->blend);
    } else {
        func_082798(data->anim, 0x11, 1);
    }
    func_084BE0(object->skeleton, data->anim);
    data->fieldDA = 0;
    return 1;
}
