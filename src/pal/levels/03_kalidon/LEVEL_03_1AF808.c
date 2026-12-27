/* RAC5 role
 * Symbol: func_1AF808
 * Name: ShowAmmoPickupMessage
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: For an enabled pickup with a matching ID, refreshes the HUD and formats the
 *   item message. Plays the available positional sound and displays the message with
 *   duration 75.
 * Evidence: func_023D10 fills the 64-byte buffer D_003B21C8. func_0B6F30 and
 *   func_0B8D78 both receive 75. The nearby ammo pickup routines suggest the item type,
 *   but the sound name is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1B0D60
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

extern char D_003B21C8[];
extern void *D_00221918;
extern unsigned int D_0020C638;

extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void func_0B7028(unsigned int index, unsigned int value);
extern void func_0B6F30(int index, int value);
extern void func_023D10(void *o, char *buf, int x, unsigned int kind, int n);
extern void func_1306C8(unsigned char *text, unsigned int count);
extern void func_0B8CD0(void);
extern void func_0B8D78(int index, char *name, int flag, int value);

void func_1AF808(Obj *o, Msg *msg)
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
    func_0B7028(0, a->f40);
    func_0B6F30(0, 0x4B);
    ((void (*)(void *, char *, int, unsigned int, int, int))func_023D10)(
        (void *)msg->id, D_003B21C8, r54->b18, a->f3C, r54->b20, 0x40);
    func_1306C8((unsigned char *)D_003B21C8, 0x40);
    if (D_00221918 != 0) {
        SND_PlayPositionalSound(D_00221918, o->pos, 0.0f, 0, D_0020C638);
    }
    func_0B8CD0();
    func_0B8D78(msg->f08, D_003B21C8, 0, 0x4B);
}
