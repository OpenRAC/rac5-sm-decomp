/* USA SurvivalBotTeleport update callback. The Metalis link has
 * 1068 of 1044 bytes with 234 differing words from +0x30. Retry with
 * the first rand call site and the track phase branch layout verified.
 */

typedef struct Track Track;
typedef struct Voice Voice;
typedef struct TrackDefinition TrackDefinition;

typedef struct {
    float x;
    float y;
    float z;
} Position;

typedef struct {
    char pad00[0x18];
    Position first;
    Position second;
    Position origin;
    unsigned int elapsed;
    unsigned int duration;
    Track *tracks[6];
} TeleportState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    unsigned char phase;
    char pad47[0x11];
    TeleportState *state;
    char pad5c[0x14];
    float time;
} Actor;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1c;
    float f20;
} Sound;

extern Sound *D_002225F4;
extern TrackDefinition D_002225F8;
extern Position D_00231808;
extern int rand(void);
extern void func_083E30(Actor *owner, int sound, Voice **handle, int loop, int c4, int b1,
                        unsigned char priority, int b0, float x, float y, float z, float w);
extern void func_1C78B8(char *object);
extern void func_08FE08(Position *position, unsigned int id, float value);
extern Track *func_074150(void);
extern void func_0741E0(Track *track, TrackDefinition *definition, Position *origin,
                        Position *end, Position *up);
extern void func_074828(int value, void *definition);
extern void func_0744E0(Track *track, TrackDefinition *definition);

void func_1C7448(Actor *object)
{
    unsigned char mode = object->mode;
    TeleportState *state;
    unsigned int i;

    if (mode == 1) {
        object->time += 1.0f;
        if (20.0f <= object->time) {
            Sound *sound = D_002225F4;
            if (sound)
                func_083E30(object, (int)sound, 0, 0, 0, 0, 0, 1,
                            sound->f14, sound->f18, sound->f1c, sound->f20);
            object->time = 0.0f;
            object->mode = 2;
        }
        return;
    }
    if ((unsigned char)(mode - 2) >= 2)
        return;

    object->time += 1.0f;
    if (45.0f <= object->time && mode != 3) {
        object->mode = 3;
        object->time = 0.0f;
        return;
    }
    if (100.0f <= object->time) {
        object->mode = 0;
        func_1C78B8((char *)object);
        object->time = 0.0f;
        return;
    }

    state = object->state;
    if (rand() % 3 == 0)
        func_08FE08(&state->origin, 0xFFFFFFFFu, 1.0f);

    switch (object->phase) {
    case 0:
        if (++state->elapsed > state->duration) {
            int ticks = rand();
            state->elapsed = 0;
            state->duration = ticks % 5;
            object->phase = 1;
        }
        if (!state->tracks[0]) {
            for (i = 0; i < 3; ++i) {
                Track *track = func_074150();
                state->tracks[i] = track;
                func_0741E0(track, &D_002225F8, &state->origin, &state->first, &D_00231808);
            }
        }
        break;
    case 1:
        if (++state->elapsed > state->duration) {
            state->duration = rand() % 5;
            object->phase = 2;
            state->elapsed = 0;
        }
        if (state->tracks[3]) {
            for (i = 3; i < 6; ++i) {
                func_074828((int)state->tracks[i], &D_002225F8);
                state->tracks[i] = 0;
            }
        }
        break;
    case 2:
        if (++state->elapsed > state->duration) {
            int ticks = rand();
            state->elapsed = 0;
            state->duration = ticks % 5;
            object->phase = 3;
        }
        if (!state->tracks[3]) {
            for (i = 3; i < 6; ++i) {
                Track *track = func_074150();
                state->tracks[i] = track;
                func_0741E0(track, &D_002225F8, &state->origin, &state->second, &D_00231808);
            }
        }
        break;
    case 3:
        if (++state->elapsed > state->duration) {
            state->duration = rand() % 5;
            object->phase = 0;
            state->elapsed = 0;
        }
        if (state->tracks[0]) {
            for (i = 0; i < 3; ++i) {
                func_074828((int)state->tracks[i], &D_002225F8);
                state->tracks[i] = 0;
            }
        }
        break;
    }

    for (i = 0; i < 6; ++i) {
        if (state->tracks[i])
            func_0744E0(state->tracks[i], &D_002225F8);
    }
}
