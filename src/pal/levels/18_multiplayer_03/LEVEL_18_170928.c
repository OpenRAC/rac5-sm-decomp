/* RAC5 role
 * Symbol: func_170928
 * Name: ShowAmmoPickupNotice
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: For a matching owner, starts the player's indicator, builds a pickup message
 *   and shows it for 75 frames. Plays the positional sound if present.
 * Evidence: func_020F40 fills a 64-byte buffer and func_0A6FA8 targets the event slot.
 *   The nearby PowerupAmmo handlers suggest ammunition.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x171CC8
 */
typedef struct {
    char pad00[0xF4];
    int wF4;
} Owner;

typedef struct {
    char pad00[0x3C];
    int w3C;
    int w40;
} Info;

typedef struct {
    Owner *owner;
    unsigned int flags;
    Info *info;
} State;

typedef struct {
    char pad00[0x18];
    unsigned char b18;
    char pad19[0x20 - 0x19];
    unsigned char b20;
} Cfg;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x54 - 0x3C];
    Cfg *cfg;
    State *state;
} Obj;

typedef struct {
    Owner *owner;
    char pad04[4];
    int slot;
} Event;

extern unsigned char D_002E5898[0x40];
extern void *D_001BF620;
extern unsigned int D_001A2F64;

extern void func_0A5238(unsigned int index, unsigned int value);
extern void func_0A5140(int index, int value);
extern void func_020F40(Owner *owner, unsigned char *text, int a, int b, int c, int d);
extern void func_10DE30(unsigned char *text, unsigned int count);
extern void func_0A6F00(void);
extern void func_0A6FA8(int index, char *name, int flag, int value);
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_170928(Obj *o, Event *ev)
{
    State *s;
    Cfg *cfg;
    Info *info;

    s = o->state;
    cfg = o->cfg;
    info = s->info;
    if ((s->flags & 1) == 0) {
        return;
    }
    if (s->owner != ev->owner) {
        return;
    }
    func_0A5238(s->owner->wF4 - 1, info->w40);
    func_0A5140(s->owner->wF4 - 1, 0x4B);
    func_020F40(ev->owner, D_002E5898, cfg->b18, info->w3C, cfg->b20, 0x40);
    func_10DE30(D_002E5898, 0x40);
    if (D_001BF620 != 0) {
        SND_PlayPositionalSound(D_001BF620, o->pos, 0.0f, 0, D_001A2F64);
    }
    func_0A6F00();
    func_0A6FA8(ev->slot, (char *)D_002E5898, 0, 0x4B);
}
