/* RAC5 role
 * Symbol: func_0548D8
 * Name: StartLevelUpEffect
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Sets both activation flags and starts a timer just over 75 frames. Plays a
 *   sound at the player's position if one is configured.
 * Evidence: UpdatePlayer calls this just after func_047AB0 increments the player's index
 *   and refills two values. That sequence suggests a level increase.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x054A00
 */
/* RAC5 role
 * Symbol: func_054930
 * Name: FollowPlayerWithParticle
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: high
 * Behavior: Keeps a travel particle at its original horizontal offset from the moving
 *   player.
 * Evidence: UpdateTravelEffect installs this callback and saves the slot and both
 *   offsets. func_112CE8 supplies the player's current position.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x054A58
 */
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void *D_001A23C4;
extern unsigned int D_001A1AE4;

extern void *func_112CE8(int index);
void func_0D4588(char *obj);

void func_0548D8(char *obj)
{
    *(float *)(obj + 0x588) = (90.00179290771484f / STEP);
    *(unsigned char *)(obj + 0x594) = *(int *)(obj + 0x584) = 1;
    if (D_001A23C4 != 0) {
        SND_PlayPositionalSound(D_001A23C4, obj + 0x30, 0.0f, 0, D_001A1AE4);
    }
}

void func_054930(char *obj)
{
    char *p;
    char *r;

    p = obj + 0x24;
    r = func_112CE8(*(signed char *)(p + 0x32));
    *(float *)(obj + 0x0C) = *(float *)(r + 0x30) + *(float *)(p + 0x34);
    *(float *)(obj + 0x14) = *(float *)(r + 0x38) + *(float *)(p + 0x38);
    func_0D4588(obj);
}
