/* RAC5 role
 * Symbol: func_058AA8
 * Name: StartPlayerBodyEffect
 * Kind: inferred
 * Subsystem: Player / Effects
 * Confidence: medium
 * Behavior: Starts a timed effect of the player: sets its timer to about 90,
 *   its state word and its active byte to 1, and plays a positional sound at
 *   the player's position when the sound is loaded. Returns nothing.
 * Evidence: The accepted player update calls it right after a successful
 *   test, D_001DE6A4 holds a sound that is looked up by signature, and
 *   D_001DDDB8 is passed as the sound flags. What the effect looks like is not
 *   established.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x058C30
 */

/* LEVEL_09.REL:0x058C30 */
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
} D_001DE6A4;
extern unsigned int D_001DDDB8;

void func_058AA8(Player *player)
{
    player->timer = (90.00179290771484f / STEP);
    player->active = player->state = 1;
    if (D_001DE6A4.sound != 0) {
        SND_PlayPositionalSound(D_001DE6A4.sound, &player->position, 0.0f, 0, D_001DDDB8);
    }
}
