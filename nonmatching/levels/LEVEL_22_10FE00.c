/* USA LEVEL_22.REL:0x10FE00.
 * 816 bytes. The pinned route emits 788 bytes, first differing at entry.
 * Reopen on the camera-subsystem call contracts and source form for the
 * shared position update and the three mode branches.
 */
typedef struct {
    char pad00[0x24];
    float direction[3];
    char pad30[8];
    float height;
} CameraMarker;

typedef struct {
    CameraMarker *volume[4];
    CameraMarker *aim[4];
    float distance, height, first, second, pitch, rate;
    unsigned char mode, slot;
    char pad3A[2];
    float extra;
} CameraSettings;

typedef struct {
    char pad00[0x45];
    unsigned char enabled;
    char pad46[0xE];
    CameraSettings *settings;
    float *position;
} CameraTweaker;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[0xCC];
    unsigned short mode;
} CameraActor;

extern CameraActor D_00186D40;
extern int D_00153CFC;
extern int D_001668A4;

extern void func_0319C0(void *actor);
extern int func_1311E0(int record, unsigned int index);
extern int func_0764B0(void *volume, float *position);
extern void func_003468(int slot, int mode, float value, float rate);
extern void func_003498(int slot, int mode, float value, float rate);
extern void func_003608(int slot, int mode, float value, float rate);
extern void func_0038D8(float height, float scale);
extern void func_0038C8(float distance);
extern void func_0035B8(int slot, int mode, float value, float rate);
extern char *func_0031D0(void);
extern void func_003638(float *direction, void *slot, void *mode, float rate);
extern void func_0032E8(unsigned long long enabled);
extern float sqrtf(float square);
extern float atan2f(float y, float x);

void func_10FE00(CameraTweaker *object)
{
    CameraActor *player = &D_00186D40;
    CameraSettings *settings = object->settings;
    float *position = object->position;
    CameraActor *watched;
    int selected = -1;
    unsigned int i;

    func_0319C0(player);
    if (D_00153CFC >= 0) {
        if (D_001668A4 != 0) {
            watched = (CameraActor *)func_1311E0(D_001668A4, (unsigned char)D_00153CFC);
            if (watched == 0)
                watched = player;
            position[0] = watched->position[0];
            position[1] = watched->position[1];
            position[2] = watched->position[2];
        }
    } else {
        position[0] = player->position[0];
        position[1] = player->position[1];
        position[2] = player->position[2];
    }
    if (object->enabled != 1)
        return;

    for (i = 0; i < 4; ++i) {
        if (settings->volume[i] != 0 && func_0764B0(settings->volume[i], position))
            selected = i;
    }
    if (selected < 0 || player->mode == 5)
        return;

    func_003468(settings->slot, 2, settings->first, settings->rate);
    func_003498(settings->slot, 2, settings->second, settings->rate);
    func_003608(settings->slot, 0, settings->extra, settings->rate);
    switch (settings->mode) {
    case 0:
        func_0038D8(settings->height, 1.0f);
        func_0038C8(settings->distance);
        if (settings->pitch != 0.0f && player->mode != 3)
            func_0035B8(settings->slot, 0, settings->pitch, settings->rate);
        break;
    case 1: {
        const float *axis = (const float *)(func_0031D0() + 0xC);
        float x, y, z, dot, planar;

        func_003638(settings->volume[selected]->direction, (void *)(unsigned int)settings->slot,
                    0, settings->rate);
        func_0032E8(1);
        x = settings->volume[selected]->direction[0];
        y = settings->volume[selected]->height - position[1];
        z = settings->volume[selected]->direction[2];
        dot = x * axis[0] + y * axis[1] + z * axis[2];
        planar = sqrtf(x * x + z * z);
        if (dot != 0.0f) {
            float angle = atan2f(dot, planar);
            func_0035B8(settings->slot, 0, angle, settings->rate);
        }
        break;
    }
    case 2: {
        CameraMarker *aim = settings->aim[selected];

        if (aim == 0)
            aim = settings->volume[selected];
        func_003638(aim->direction, (void *)(unsigned int)settings->slot, 0, settings->rate);
        if (settings->pitch != 0.0f && player->mode != 3)
            func_0035B8(settings->slot, 0, settings->pitch, settings->rate);
        break;
    }
    }
}
