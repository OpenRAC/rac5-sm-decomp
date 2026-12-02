typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    Vec4 direction;
    unsigned char pad_10[0x20];
    Vec4 position;
    unsigned char pad_40[0x24];
    unsigned int flags, tint;
    unsigned char pad_6C[0xC];
    unsigned int draw_mode;
} ActorPart;

typedef struct {
    Vec4 direction;
    unsigned char pad_10[0x20];
    Vec4 position;
    unsigned char pad_40[0x40];
    Matrix camera;
    unsigned char pad_C0[0x14];
    unsigned int flags;
    unsigned char pad_D8[0x1C];
    int player_id;
    unsigned char pad_F8[0x4A4];
    ActorPart *visible_part;
    unsigned char pad_5A0[4];
    ActorPart *hidden_part;
    unsigned char pad_5A8[0x3B8];
    unsigned long long state_flags, action_flags;
    unsigned char pad_970[0x38];
    int selected_mode, previous_mode;
} Actor;

typedef struct {
    Actor *actor;
    unsigned int phase;
    float elapsed;
    int preset_index;
    unsigned char pad_10[0xD];
    unsigned char ready;
    unsigned char pad_1E[2];
} Transition;

typedef struct {
    unsigned char data[0x48];
} Preset;

typedef struct {
    unsigned char pad_00[0x14];
    float volume, near_distance, far_distance, pitch;
} SoundConfig;

typedef struct Voice Voice;

extern Transition D_002DF608[4];
extern Preset D_002DF688[];
extern const Matrix D_001CCC80;
extern const SoundConfig *D_001B831C;
extern void *D_001A2130;

extern void func_114758(Transition *entry);
extern void func_114900(Transition *entry, Preset *preset);
extern void func_037D78(Actor *actor);
extern const Matrix *func_000DD0(void);
extern int func_0A1F18(int index, int offset);
extern void func_0A2180(int index, void *message, int offset, unsigned int color);
extern void func_021578(Actor *actor, int state);
extern int func_112BD0(int mode);
extern char *func_10F330(int id);
extern void func_0A4320(void *index, void *label, void *text, void *a, void *b);
extern void func_114300(Actor *actor, Matrix *transform);
extern char *func_112D18(ActorPart *part);
extern void func_06C090(void *context, Actor *actor, char *animation);
extern void func_073518(ActorPart *part, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float volume, float near_distance, float far_distance, float pitch);
extern void func_038050(Actor *actor, int active);
extern void func_0B93E0(unsigned char value);
extern float sqrtf(float value);

static inline void refresh_camera(Actor *actor)
{
    const Matrix *source;

    func_037D78(actor);
    source = func_000DD0() != 0 ? func_000DD0() : &D_001CCC80;
    actor->camera.row[2] = source->row[2];
    actor->camera.row[0] = source->row[0];
    actor->camera.row[1] = source->row[1];
    actor->camera.row[3] = source->row[3];
}

void func_113880(float delta)
{
    unsigned int i;

    for (i = 0; i < 4; ++i) {
        Transition *entry = &D_002DF608[i];
        Actor *actor = entry->actor;

        entry->elapsed += delta;
        if (actor != 0 && actor->player_id == 0) {
            func_114758(entry);
            continue;
        }
        switch (entry->phase) {
        case 1: {
            int mode;

            if (entry->ready != 0) {
                entry->phase = 3;
                continue;
            }
            entry->phase = 2;
            entry->elapsed = 0.0f;
            func_114900(entry, &D_002DF688[entry->preset_index]);
            refresh_camera(actor);
            if (func_0A1F18(actor->player_id - 1, -0x33) == 0)
                func_0A2180(actor->player_id - 1, 0, -0x33, 0xFFFFFFFFu);
            actor->hidden_part->position.y += 10000.0f;
            actor->hidden_part->flags |= 0x20;
            func_021578(actor, 1);
            mode = func_112BD0(2) != 0 ? 2 : 0;
            actor->selected_mode = mode;
            actor->previous_mode = mode;
            break;
        }
        case 2:
            if (entry->ready != 0) {
                entry->phase = 3;
                continue;
            }
            refresh_camera(actor);
            if (entry->elapsed > 4.0f)
                entry->phase = 3;
            break;
        case 3: {
            int index = actor->player_id - 1;
            char *text = func_10F330(0x239);

            func_0A4320((void *)index, 0, text, 0, 0);
            refresh_camera(actor);
            if ((actor->flags & 0x4000) != 0) {
                Matrix transform;

                transform.row[2] = actor->camera.row[2];
                transform.row[0] = actor->camera.row[0];
                transform.row[1] = actor->camera.row[1];
                transform.row[3] = actor->position;
                func_114300(actor, &transform);
                actor->visible_part->flags |= 0x40;
                actor->visible_part->tint = 0x01FFFFFF;
                actor->state_flags |= 0x1000000000000000ULL;
                actor->action_flags &= ~4ULL;
                entry->ready = 1;
            }
            if (entry->ready != 0) {
                char *animation = func_112D18(actor->visible_part);
                const SoundConfig *sound;

                func_06C090(D_001A2130, actor, animation);
                actor->visible_part->draw_mode &= 0xFFF0FFFFu;
                entry->phase = 4;
                sound = D_001B831C;
                entry->elapsed = 0.0f;
                if (sound != 0)
                    func_073518(actor->visible_part, (int)sound, 0, 0, 0, 0, 0, 1,
                                sound->volume, sound->near_distance, sound->far_distance, sound->pitch);
            }
            break;
        }
        case 4:
            if ((actor->action_flags & 4) != 0 || 2.0f <= entry->elapsed) {
                entry->elapsed = 0.0f;
                entry->phase = 5;
            }
            break;
        case 5: {
            float blend = 1.0f - entry->elapsed;
            float fade = entry->elapsed * 255.0f;
            unsigned int alpha = (int)(blend + fade);
            unsigned int gray = (int)(blend * 255.0f + fade);

            actor->visible_part->tint = alpha << 24 | gray << 16 | gray << 8 | gray;
            if (1.0f <= entry->elapsed) {
                float magnitude;

                actor->visible_part->flags &= ~0x40u;
                actor->visible_part->tint = 0xFFFFFFFFu;
                actor->state_flags &= ~0x1000000000000000ULL;
                entry->phase = 6;
                entry->elapsed = 0.0f;
                magnitude = actor->direction.x * actor->direction.x +
                            actor->direction.y * actor->direction.y +
                            actor->direction.z * actor->direction.z;
                if (!(magnitude < 2.384185791015625e-7f)) {
                    float scale = 1.0f / sqrtf(magnitude);

                    actor->direction.x *= scale;
                    actor->direction.z *= scale;
                    actor->direction.y *= scale;
                }
                actor->visible_part->direction.x = actor->direction.x;
                actor->visible_part->direction.y = actor->direction.y;
                actor->visible_part->direction.z = actor->direction.z;
                actor->visible_part->draw_mode =
                    (actor->visible_part->draw_mode & 0xFFF0FFFFu) | 0x20000;
            }
            break;
        }
        case 6:
            func_114758(entry);
            continue;
        default:
            continue;
        }
        func_038050(actor, 0);
        func_0B93E0(5);
    }
}

/*
 * USA LEVEL_16.REL 0x113880 to 0x114010 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1876 of 1936 code bytes, 470 differing words, first at +0x4.
 * Packed switch table has 6 differing words, first at +0x0.
 * Confirm the incoming frame delta at each caller and its ancestor, then compare the transform copies and sqrtf scheduling.
 */
