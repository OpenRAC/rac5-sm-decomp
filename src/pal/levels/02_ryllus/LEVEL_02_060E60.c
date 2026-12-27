/* RAC5 role
 * Symbol: func_060E60
 * Name: StartPlayerBodyEffect
 * Kind: inferred
 * Subsystem: Player / Effects
 * Confidence: medium
 * Behavior: Starts a timed effect of the player: sets its timer to about 90,
 *   its state word and its active byte to 1, and plays a positional sound at
 *   the player's position when the sound is loaded. Returns nothing.
 * Evidence: The accepted player update calls it right after a successful
 *   test, D_00209864 holds a sound that is looked up by signature, and
 *   D_00208C38 is passed as the sound flags. What the effect looks like is not
 *   established.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x060FE8
 */

/* LEVEL_02.REL:0x060FE8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0x584 - 0x3C];
    int state;
    float timer;
    char pad58C[0x594 - 0x58C];
    unsigned char active;
} Player;

extern int SND_PlayPositionalSound(void *sound, const Vec3 *position, float volume, void **link, unsigned int frame)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

extern struct {
    void *sound;
} D_00209864;
extern unsigned int D_00208C38;

void func_060E60(Player *player)
{
    player->timer = (90.00179290771484f / STEP);
    player->active = player->state = 1;
    if (D_00209864.sound != 0) {
        SND_PlayPositionalSound(D_00209864.sound, &player->position, 0.0f, 0, D_00208C38);
    }
}
