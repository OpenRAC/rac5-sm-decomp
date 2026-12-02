/* USA LEVEL_24.REL, 0x1726B8. MiniTurretGlove update.
 * Pinned GNU EE and SN link.
 * 1084/1100 bytes, 189 differing words from +0x0.
 * The named sqrtf calls are shifted.
 * Review the timer layout and the aggregate input result, then compare the square-root fallback sites.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float values[16];
} Mat4;

typedef struct {
    unsigned int low;
    int high;
} InputBits;

typedef struct {
    char pad00[0x40];
    int quantity;
} Gadget;

typedef struct {
    char pad00[0x10];
    Vec3 normal;
} Surface;

typedef struct {
    char *player;
    int mode;
    float cooldown;
    float release_timer;
    Vec3 point;
    struct Rec *release_target;
    char query_result[0x29];
    unsigned char valid_result;
} State;

typedef struct {
    Mat4 transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Actor;

typedef struct {
    char pad00[0x24];
    int input_mode;
} Settings;

extern Surface *D_002015DC;
extern const Vec3 D_001F1B18;
extern void *D_00360C58;
extern float D_00360C68;
extern float D_00360C6C;
extern Settings *D_001C4C2C;

extern struct Rec *func_172B08(int actor, unsigned int player);
extern int func_022400(int slot, int selector);
extern InputBits func_034DC8(void);
extern void func_033138(void *player, int enable);
extern int func_034258(void);
extern void func_11BA10(Vec3 *out, Mat4 *matrix, const Vec3 *point);
extern void func_171E58(Surface *surface, struct Rec *target, Vec3 *point, Vec3 *direction, float length);
extern int func_0771B0(char *actor, int value);
extern int func_021A40(char *player);
extern char *func_034508(char *player);
extern int func_0641D0(char *player);
extern unsigned char func_064898(Actor *actor, char *position, int player_kind,
                                 Vec3 *point, char *result, void *context,
                                 int flags, int extra);
extern char *func_081118(int mask);
extern float sqrtf(float value);

void func_1726B8(Actor *actor)
{
    State *state = actor->state;
    char *player = state->player;
    Gadget *gadget;
    InputBits input;
    Surface *surface;

    if (state->release_target == 0) {
        state->release_target = func_172B08((int)actor, (unsigned int)player);
        if (state->release_target == 0)
            return;
    }

    gadget = (Gadget *)func_022400(14, *(int *)(player + 0xF8));
    input = func_034DC8();
    surface = D_002015DC;
    func_033138(player, 0);

    if (state->release_timer != 0.0f) {
        int mode = func_034258();
        float remaining = state->release_timer - 1.0f;
        state->release_timer = remaining;
        if (remaining <= 0.0f ||
            ((input.low & 0x20) != 0 && mode != 30 && remaining <= 8.0f)) {
            Vec3 point;
            Vec3 delta;
            float dot;
            float square;
            float length = 0.0f;

            state->release_timer = 0.0f;
            func_11BA10(&point, &actor->transform, &D_001F1B18);
            delta.x = state->point.x - point.x;
            delta.y = state->point.y - point.y;
            delta.z = state->point.z - point.z;
            dot = delta.x * surface->normal.x + delta.y * surface->normal.y +
                  delta.z * surface->normal.z;
            delta.x += surface->normal.x * -dot;
            delta.y += surface->normal.y * -dot;
            delta.z += surface->normal.z * -dot;
            square = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (!(square < 2.384185791015625e-7f)) {
                float scale;
                length = sqrtf(square);
                scale = 1.0f / length;
                delta.x *= scale;
                delta.y *= scale;
                delta.z *= scale;
            }
            if (0.0f <= dot) {
                func_171E58(surface, state->release_target, &point, &delta, D_00360C6C);
            } else {
                length /= sqrtf((dot * -4.0f) / D_00360C68);
                func_171E58(surface, state->release_target, &point, &delta, length);
            }
        }
    }

    if (state->cooldown != 0.0f) {
        state->cooldown -= 1.0f;
        if (state->cooldown < 0.0f)
            state->cooldown = 0.0f;
    }
    if (state->mode == 4 && func_0771B0((char *)actor, 0) != 0)
        actor->mode = 0;

    if (state->cooldown == 0.0f && func_021A40(player) != 0 && (input.low & 0x20) != 0) {
        char *position = func_034508(state->player);
        int player_kind = func_0641D0(player);
        state->valid_result = func_064898(actor, position, player_kind, &state->point,
                                          state->query_result, &D_00360C58, 0, 0);
        if (state->valid_result != 0 && (actor->mode == 0 || actor->mode == 5)) {
            unsigned int buttons = *(unsigned int *)(func_081118(2) + 4);
            unsigned int mask = D_001C4C2C->input_mode == 2 ? 0x2200 : 0x2000;

            if ((buttons & mask) != 0) {
                --gadget->quantity;
                state->cooldown = 180.0f;
                state->release_timer = 26.0f;
                actor->mode = 5;
                state->valid_result = 0;
            }
        }
    }
}
