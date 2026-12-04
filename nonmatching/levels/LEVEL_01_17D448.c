/*
 * USA LEVEL_01.REL:0x17D448, pinned -O2 -G0.
 * 320/328 linked bytes, 71 differing words,
 * first difference at +0x4.
 * Reopen when evidence can resolve the sound update declaration and the
 * lifetime of the selected clamp operand.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Sound {
    char pad00[0x14];
    float gain;
    char pad18[0xC];
    Vec3 position;
} Sound;

typedef struct {
    float pad00;
    float gain;
    char pad08[0xC];
    float release;
} SoundRow;

extern SoundRow D_00222A20[];
extern void func_17D370(Sound **slot, int index, const Vec3 *position, float scale);
extern void func_17D3E8(Sound *sound);

void func_17D448(Sound **slot, int index, const Vec3 *position, float scale)
{
    Sound *sound;
    float target;
    float down;
    float minimum = 0.0f;
    float up;
    const float *next;

    if (*slot == 0 && scale > 0.0f)
        func_17D370(slot, index, position, scale);
    if (*slot == 0)
        return;

    sound = *slot;
    target = scale * D_00222A20[index].gain;
    if (target < sound->gain) {
        down = sound->gain - D_00222A20[index].release;
        next = minimum < down ? &down : &minimum;
    } else {
        up = sound->gain + D_00222A20[index].release;
        next = up < target ? &up : &target;
    }
    sound->gain = *next;
    sound = *slot;
    if (sound->gain <= 0.0f) {
        func_17D3E8(sound);
        *slot = 0;
    } else {
        sound->position = *position;
    }
}
