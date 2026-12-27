/* RAC5 role
 * Symbol: func_1AD068
 * Name: HandleAreaPrompt
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Resets the prompt on entry and submits text 5713 while inside the volume.
 *   Requests action nine when the input mask includes 0x1000.
 * Evidence: func_1439E8 supplies the text to func_0C0280. Saving the volume result
 *   prevents repeated resets. The action's destination is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1AE500
 */
typedef struct Rec {
    int w00;
} Rec;

typedef struct Obj {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Rec *rec;
} Obj;

extern char D_002843D0[];

struct TriggerVolume;
extern int func_08C780(const struct TriggerVolume *volume, const float *point);
extern void func_0C01D8(void *value);
extern int func_1439E8(int id);
extern void func_0C0280(void *arg0, void *arg1, void *arg2, void *arg3);
extern int func_08FFD8(int n);
extern int func_01B220(int a0, int a1);

void func_1AD068(Obj *o)
{
    char *base = D_002843D0;
    int found = func_08C780((const struct TriggerVolume *)o->rec->w00, (const float *)(base + 0x30));

    if (found != 0) {
        if (o->state == 0) {
            func_0C01D8(0);
        }
        func_0C0280(0, (void *)func_1439E8(0x1651), 0, 0);
        if (func_08FFD8(2) & 0x1000) {
            func_01B220(9, 1);
        }
    }
    o->state = found;
}
