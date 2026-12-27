/* RAC5 role
 * Symbol: func_1CEDB8
 * Name: ShowAmmoPickupMessage
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: For an enabled pickup with a matching ID, refreshes the HUD and formats the
 *   item message. Plays the available positional sound and displays the message with
 *   duration 75.
 * Evidence: func_0246C0 fills the 64-byte buffer D_003E8C20. func_0C2038 and
 *   func_0C3E80 both receive 75. The nearby ammo pickup routines suggest the item type,
 *   but the sound name is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1D02B8
 */
typedef struct {
    char pad00[0x3C];
    unsigned int f3C;
    int f40;
} Aux;

typedef struct {
    int id;
    unsigned int flags;
    Aux *aux;
} Rec58;

typedef struct {
    char pad00[0x18];
    unsigned char b18;
    char pad19[7];
    unsigned char b20;
} Rec54;

typedef struct {
    int id;
    int f04;
    int f08;
} Msg;

typedef struct {
    char pad00[0x30];
    float pos[9];
    Rec54 *rec54;
    Rec58 *rec58;
} Obj;

extern char D_003E8C20[];
extern void *D_002520E0;
extern unsigned int D_0023CB38;

extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void func_0C2130(unsigned int index, unsigned int value);
extern void func_0C2038(int index, int value);
extern void func_0246C0(void *o, char *buf, int x, unsigned int kind, int n);
extern void func_143838(unsigned char *text, unsigned int count);
extern void func_0C3DD8(void);
extern void func_0C3E80(int index, char *name, int flag, int value);

void func_1CEDB8(Obj *o, Msg *msg)
{
    Rec58 *r58 = o->rec58;
    Rec54 *r54 = o->rec54;
    Aux *a = r58->aux;

    if ((r58->flags & 1) == 0) {
        return;
    }
    if (r58->id != msg->id) {
        return;
    }
    func_0C2130(0, a->f40);
    func_0C2038(0, 0x4B);
    ((void (*)(void *, char *, int, unsigned int, int, int))func_0246C0)(
        (void *)msg->id, D_003E8C20, r54->b18, a->f3C, r54->b20, 0x40);
    func_143838((unsigned char *)D_003E8C20, 0x40);
    if (D_002520E0 != 0) {
        SND_PlayPositionalSound(D_002520E0, o->pos, 0.0f, 0, D_0023CB38);
    }
    func_0C3DD8();
    func_0C3E80(msg->f08, D_003E8C20, 0, 0x4B);
}
