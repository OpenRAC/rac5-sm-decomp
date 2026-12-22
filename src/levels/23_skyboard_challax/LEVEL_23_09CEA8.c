/* RAC5 role
 * Symbol: func_09CEA8
 * Name: StepFade
 * Kind: descriptive
 * Subsystem: Screen fade / Sound volume
 * Confidence: medium
 * Behavior: Steps one fade record. While its counter runs the value rises by
 *   the up rate, afterwards it falls by the down rate, always between 0 and
 *   the maximum. A record with the shared flag set also competes for
 *   D_001C9CD4: the first one with a value above 0 becomes the owner, keeps
 *   the others from stepping and sets the volume to 1 minus value / 255; when
 *   it reaches 0 it gives the ownership back.
 * Evidence: func_025778 passes the level to SND_SetGlobalVolume and
 *   SND_SetGlobalMusicVolume. FRONTEND:0x00AB28 steps seven records of 24
 *   bytes at FRONTEND:0x1230C8, and 0x0138A8 steps one more. What the fade
 *   value draws is not shown here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x09CEA8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x09CEA8 */
typedef struct Fade {
    int max;
    unsigned char up;
    unsigned char down;
    char pad06[2];
    int value;
    char pad0C[4];
    int count;
    unsigned char shared;
} Fade;

typedef struct FadeState {
    Fade *owner;
} FadeState;

extern FadeState D_001C9CD4;
extern void func_025778(float volume);

static __inline__ int WentOut(const Fade *f, int before)
{
    return before != 0 && f->value == 0;
}

static __inline__ void Show(Fade *f)
{
    func_025778((255 - f->value) / 255.0f);
}

void func_09CEA8(Fade *f)
{
    int before;

    if (f->shared && D_001C9CD4.owner != 0 && D_001C9CD4.owner != f)
        return;
    before = f->value;
    f->value = f->count == 0 ? f->value - f->down : f->value + f->up;
    f->count--;
    if (f->count < 0)
        f->count = 0;
    if (f->value > f->max)
        f->value = f->max;
    if (f->value < 0)
        f->value = 0;
    if (!f->shared)
        return;
    if (WentOut(f, before)) {
        D_001C9CD4.owner = 0;
        Show(f);
    }
    if (D_001C9CD4.owner == 0 && f->value != 0)
        D_001C9CD4.owner = f;
    if (D_001C9CD4.owner == f)
        Show(f);
}
