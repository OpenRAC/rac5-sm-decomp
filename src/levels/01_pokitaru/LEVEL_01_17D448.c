/* RAC5 role
 * Symbol: func_17D448
 * Name: UpdatePositionalSoundVolume
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: high
 * Behavior: Keeps the positional sound of a slot at a wanted volume. When
 *   the slot is empty and the volume is above zero it starts the sound. It
 *   then moves the volume of the sound one table step toward the wanted volume
 *   times the table scale, not below zero and not above the target. At zero or
 *   less it stops the sound and clears the slot, otherwise it copies the given
 *   position into the sound.
 * Evidence: func_17D370 creates and plays a positional sound in the slot and
 *   func_17D3E8 stops one; both use the SND library functions. The scale and
 *   the step come from the 24-byte record of D_00222A20 selected by the index.
 *   Which effect each record belongs to is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x17D448; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x17D448 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    float volume;
    char pad_18[0xC];
    Vec3 position;
} Sound;

typedef struct {
    int id;
    float scale;
    char pad_08[0xC];
    float step;
} SoundInfo;

extern SoundInfo D_00222A20[];

extern void func_17D370(Sound **slot, int index, Vec3 *position, float volume);
extern void func_17D3E8(Sound *sound);

static __inline__ const float *Max(const float *a, const float *b)
{
    if (*b < *a)
        return a;
    return b;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static __inline__ void Approach(float *value, float target, const float *rate)
{
    float current;
    float step;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 9 of 82 words differ */
        current = *value;
        step = *rate;
    } while (0);
    if (target < current) {
        float next = current - step;
        float low = 0.0f;

        *value = *Max(&next, &low);
    } else {
        float next = current + step;

        *value = *Min(&next, &target);
    }
}

void func_17D448(Sound **slot, int index, Vec3 *position, float volume)
{
    if (*slot == 0) {
        if (volume > 0.0f)
            func_17D370(slot, index, position, volume);
    }
    if (*slot != 0) {
        float target = volume * D_00222A20[index].scale;

        Approach(&(*slot)->volume, target, &D_00222A20[index].step);
        if ((*slot)->volume <= 0.0f) {
            func_17D3E8(*slot);
            *slot = 0;
        } else {
            (*slot)->position = *position;
        }
    }
}
