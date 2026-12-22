/* RAC5 role
 * Symbol: func_18A4A8
 * Name: UpdatePortal
 * Kind: descriptive
 * Subsystem: Level objects / Teleporter
 * Confidence: high
 * Behavior: Updates a teleporter pad. While idle it waits for the player to
 *   stand close to a point in front of the pad and then starts, or calls
 *   func_162870 after five seconds when it has a link. When started it fades
 *   the screen color and the swirl radius out over one second, stores the
 *   player position as start, turns the player to the destination and then
 *   moves the player to the end point while fading back in. Every call it
 *   gives the pad glow a random color and emits particles; a disabled pad or a
 *   missing destination only calls func_019E40.
 * Evidence: The function is the update slot of the Lvl05Portal class. The
 *   player D_00220E40 is written at its position, aim, heading and height from
 *   the destination record, and the fades go to g_RENDEREFFECT_COLORMUL_Color
 *   and g_RENDEREFFECT_SWIRLY_InnerRadius. func_106F00 receives the three
 *   emitters of the pad data. D_001F7888 and D_001F7850 hold the glow color of
 *   an enabled and of a disabled pad. The meaning of func_019E40 codes 0x17
 *   and 6 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18A4A8; one complete USA placement
 */

/* LEVEL_05.REL:0x18A4A8 */
typedef unsigned int u32;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x10];
    Vec4 start;
    Vec4 facing;
    Vec4 end;
} Destination;

typedef struct {
    Destination *destination;
    void *link;
    unsigned char disabled;
} PadSetup;

typedef struct {
    char bytes[0x20];
} Emitter;

typedef struct {
    Emitter ring;
    Emitter sparks;
    Emitter flash;
    int segment;
    unsigned char slot;
} PadData;

typedef struct {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char step;
    char pad47[0x0D];
    PadSetup *setup;
    PadData *data;
    char pad5C[0x14];
    float time;
} Pad;

typedef struct {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x1C0];
    Vec4 heading;
    Vec4 aim;
    char pad220[0xBC];
    float height;
    float targetHeight;
} Player;

extern u32 D_001F7850;
extern u32 D_001F7888;
extern Player D_00220E40;
extern struct {
    u32 value;
} g_RENDEREFFECT_COLORMUL_Color;
extern struct {
    float value;
} g_RENDEREFFECT_SWIRLY_InnerRadius;

extern int rand(void);
extern void func_0038B8(Vec4 *direction, int a, int b, float rate);
extern int func_016670(Vec4 *position, int *segment, char *a, float radius);
extern int func_019E40(int a, int b);
extern void func_039D00(int a);
extern void func_085740(unsigned int mode);
extern void func_106F00(Emitter *emitter, int count);
extern u32 func_11CC58(u32 from, u32 to, float t);
extern void func_162870(void *link, unsigned int slot);
extern void func_17DEF0(void);
extern float func_17DF10(void);

static __inline__ float DistanceSquared(Vec4 *a, Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void AddScaled(Vec4 *out, Vec4 *a, Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Copy(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ void LerpTo(Vec4 *out, Destination *path, float t)
{
    out->x = (path->end.x - path->start.x) * t + path->start.x;
    out->y = (path->end.y - path->start.y) * t + path->start.y;
    out->z = (path->end.z - path->start.z) * t + path->start.z;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void StepTime(Pad *pad)
{
    pad->time += 0.033333335f;
    if (pad->time > 1.0f)
        pad->time = 1.0f;
}

void func_18A4A8(Pad *pad)
{
    PadSetup *setup = pad->setup;
    PadData *data = pad->data;
    Player *player = &D_00220E40;
    Vec4 *position = &player->position;
    int red;
    int blue;
    u32 color;

    func_016670(&pad->position, &data->segment, 0, 3.0f);
    if (pad->state == 0) {
        Vec4 point;

        if (DistanceSquared(position, &pad->position) >= 900.0f)
            return;
        AddScaled(&point, &pad->position, &pad->forward, -0.5f);
        point.y -= 0.5f;
        if (DistanceSquared(position, &point) <= 1.5f) {
            if (setup->disabled) {
                func_019E40(0x17, 1);
                return;
            }
            func_085740(0);
            pad->state = 1;
            pad->step = 0;
            pad->time = 0.0f;
        } else if (setup->link) {
            pad->time += 0.033333335f;
            if (pad->time >= 5.0f) {
                func_162870(setup->link, data->slot);
                return;
            }
        }
    } else if (pad->step == 0) {
        StepTime(pad);
        g_RENDEREFFECT_COLORMUL_Color.value = func_11CC58(0xFFFFFFFF, 0xFFFF0000, pad->time);
        g_RENDEREFFECT_SWIRLY_InnerRadius.value = Lerp(func_17DF10(), -64.0f, pad->time);
        if (pad->time == 1.0f) {
            Destination *destination = setup->destination;

            if (destination == 0) {
                func_019E40(6, 1);
                return;
            }
            player->height = player->targetHeight = destination->end.y;
            Copy(&destination->start, position);
            Copy(&player->aim, &destination->facing);
            Copy(&player->heading, &destination->facing);
            pad->time = 0.0f;
            pad->step = 1;
        }
    } else if (pad->step == 1) {
        func_0038B8(&setup->destination->facing, 100, 3, 0.1f);
        func_039D00(0);
        func_17DEF0();
        StepTime(pad);
        LerpTo(position, setup->destination, pad->time);
        g_RENDEREFFECT_COLORMUL_Color.value = func_11CC58(0xFFFF0000, 0xFFFFFFFF, pad->time);
        {
            float inner = -64.0f;

            g_RENDEREFFECT_SWIRLY_InnerRadius.value = Lerp(inner, func_17DF10(), pad->time);
        }
        if (pad->time == 1.0f) {
            func_085740(2);
            pad->state = 0;
            pad->time = 0.0f;
        }
    }
    if (rand() >> 30) {
        red = RandomInt(5) + 0x40;
        blue = RandomInt(0x40);
    } else {
        red = RandomInt(0x45);
        blue = 0;
    }
    color = 0xFF000000;
    color = color | (red << 16) | blue;
    if (setup->disabled) {
        D_001F7888 = 0xFFFFFFFF;
        D_001F7850 = color;
    } else {
        D_001F7888 = color;
    }
    func_106F00(&data->ring, 1);
    func_106F00(&data->sparks, 8);
    if (RandomInt(30) < 2)
        func_106F00(&data->flash, 1);
}
