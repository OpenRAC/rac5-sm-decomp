/* RAC5 role
 * Symbol: func_053D38
 * Name: StartLevelUpEffect
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Sets both activation flags and starts a timer just over 75 frames. Plays a
 *   sound at the player's position if one is configured.
 * Evidence: UpdatePlayer calls this just after func_046D40 increments the player's index
 *   and refills two values. That sequence suggests a level increase.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x053E60
 */
/* RAC5 role
 * Symbol: func_053D90
 * Name: FollowPlayerWithParticle
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: high
 * Behavior: Keeps a travel particle at its original horizontal offset from the moving
 *   player.
 * Evidence: UpdateTravelEffect installs this callback and saves the slot and both
 *   offsets. func_113490 supplies the player's current position.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x053EB8
 */
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void *D_001A3544;
extern unsigned int D_001A2C64;

extern void *func_113490(int index);
void func_0D3E60(char *obj);

void func_053D38(char *obj)
{
    *(float *)(obj + 0x588) = (90.00179290771484f / STEP);
    *(unsigned char *)(obj + 0x594) = *(int *)(obj + 0x584) = 1;
    if (D_001A3544 != 0) {
        SND_PlayPositionalSound(D_001A3544, obj + 0x30, 0.0f, 0, D_001A2C64);
    }
}

void func_053D90(char *obj)
{
    char *p;
    char *r;

    p = obj + 0x24;
    r = func_113490(*(signed char *)(p + 0x32));
    *(float *)(obj + 0x0C) = *(float *)(r + 0x30) + *(float *)(p + 0x34);
    *(float *)(obj + 0x14) = *(float *)(r + 0x38) + *(float *)(p + 0x38);
    func_0D3E60(obj);
}
