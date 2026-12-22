/* RAC5 role
 * Symbol: func_1C7448
 * Name: UpdateSurvivalBotTeleport
 * Kind: descriptive
 * Subsystem: Effects / Survival bot teleport
 * Confidence: high
 * Behavior: Runs the teleport effect of a survival bot. In mode 1 it waits
 *   20 frames, plays a sound and enters mode 2; mode 3 follows after 45
 *   frames, and after 100 frames in total the effect is cleaned up and returns
 *   to mode 0. While it runs it flashes at the effect's origin on one frame in
 *   three. A four-step cycle with random waits of up to four frames starts and
 *   stops two sets of three beams between the origin and two other points, and
 *   every live beam is updated each frame.
 * Evidence: The class callback table names this slot
 *   SurvivalBotTeleport::update. func_074150 allocates a beam, func_0741E0
 *   sets it up between two points, func_0744E0 updates it and func_074828
 *   releases it, all with the setup record D_002225F8. func_1C78B8 releases
 *   the remaining beams and func_08FE08 receives a position, a color and a
 *   size.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C7448; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C7448 */
typedef struct Track Track;
typedef struct TrackSetup TrackSetup;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x18];
    Vec3 first;
    Vec3 second;
    Vec3 origin;
    unsigned int elapsed;
    unsigned int duration;
    Track *tracks[6];
} TeleportState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;
    unsigned char phase;
    char pad_47[0x11];
    TeleportState *state;
    char pad_5C[0x14];
    float time;
} Object;

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

extern SoundPreset *D_002225F4;
extern TrackSetup D_002225F8;
extern Vec3 D_00231808;

extern int rand(void);
extern void func_083E30(Object *object, SoundPreset *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern void func_1C78B8(char *object);
extern void func_08FE08(Vec3 *position, unsigned int color, float size);
extern Track *func_074150(void);
extern void func_0741E0(Track *track, TrackSetup *setup, Vec3 *from, Vec3 *to, Vec3 *axis);
extern void func_074828(Track *track, TrackSetup *setup);
extern void func_0744E0(Track *track, TrackSetup *setup);

static __inline__ void PlayPreset(Object *object, SoundPreset *sound)
{
    if (sound)
        func_083E30(object, sound, 0, 0, 0, 0, 0, 1,
                    sound->setting[0], sound->setting[1], sound->setting[2], sound->setting[3]);
}

static __inline__ int Random(int count)
{
    return rand() % count;
}

void func_1C7448(Object *object)
{
    if (object->mode == 1) {
        object->time += 1.0f;
        if (object->time >= 20.0f) {
            PlayPreset(object, D_002225F4);
            object->time = 0.0f;
            object->mode = 2;
        }
    } else if (object->mode == 2 || object->mode == 3) {
        object->time += 1.0f;
        if (object->time >= 45.0f && object->mode != 3) {
            object->mode = 3;
            object->time = 0.0f;
        } else if (object->time >= 100.0f) {
            object->mode = 0;
            func_1C78B8((char *)object);
            object->time = 0.0f;
        } else {
            TeleportState *state = object->state;
            unsigned int i;

            if (Random(3) == 0)
                func_08FE08(&state->origin, 0xFFFFFFFF, 1.0f);
            switch (object->phase) {
            case 0:
                if (++state->elapsed > state->duration) {
                    state->duration = Random(5);
                    state->elapsed = 0;
                    object->phase = 1;
                }
                if (!state->tracks[0]) {
                    unsigned int i;

                    for (i = 0; i < 3; i++) {
                        state->tracks[i] = func_074150();
                        func_0741E0(state->tracks[i], &D_002225F8, &state->origin, &state->first, &D_00231808);
                    }
                }
                break;
            case 1:
                if (++state->elapsed > state->duration) {
                    state->duration = Random(5);
                    object->phase = 2;
                    state->elapsed = 0;
                }
                if (state->tracks[3]) {
                    unsigned int i;

                    for (i = 3; i < 6; i++) {
                        func_074828(state->tracks[i], &D_002225F8);
                        state->tracks[i] = 0;
                    }
                }
                break;
            case 2:
                if (++state->elapsed > state->duration) {
                    state->duration = Random(5);
                    state->elapsed = 0;
                    object->phase = 3;
                }
                if (!state->tracks[3]) {
                    unsigned int i;

                    for (i = 3; i < 6; i++) {
                        state->tracks[i] = func_074150();
                        func_0741E0(state->tracks[i], &D_002225F8, &state->origin, &state->second, &D_00231808);
                    }
                }
                break;
            case 3:
                if (++state->elapsed > state->duration) {
                    state->duration = Random(5);
                    object->phase = 0;
                    state->elapsed = 0;
                }
                if (state->tracks[0]) {
                    unsigned int i;

                    for (i = 0; i < 3; i++) {
                        func_074828(state->tracks[i], &D_002225F8);
                        state->tracks[i] = 0;
                    }
                }
                break;
            }
            for (i = 0; i < 6; i++) {
                if (state->tracks[i])
                    func_0744E0(state->tracks[i], &D_002225F8);
            }
        }
    }
}
