/* RAC5 role
 * Symbol: func_18B660
 * Name: FadeOnVolumeInput
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Waits for input mask 0x4000000 inside the volume and starts a black fade with
 *   two intervals of 38. Activates the linked owner when the fade completes.
 * Evidence: The volume test advances to state one. Only a successful func_0A7150 check
 *   sets flag 0x200000 and runs the player update.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18CAC8
 */
typedef struct {
    int target;
    char *owner;
} Link;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x0E];
    Link *link;
} Obj;

typedef struct Fx Fx;

extern Fx D_0023E540;
extern unsigned int func_017918(void);
struct TriggerVolume;
extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_0A7118(int a, int color, int w, int h, int kind, int z);
extern int func_0A7150(int a);
extern void func_04A5B0(Fx *fx, Obj *o);
extern void func_07CCA0(Obj *o, int flag);

void func_18B660(Obj *o)
{
    Link *link = o->link;
    char *at;

    switch (o->state) {
    case 0:
        if ((func_017918() & 0x4000000) != 0) {
            at = (char *)&D_0023E540;
            at += 0x30;
            if (func_084D08((const struct TriggerVolume *)link->target, (const float *)at) != 0) {
                o->state = 1;
            }
        }
        break;
    case 1:
        func_0A7118(0, 0xFF000000, 0x26, 0x26, 2, 0);
        if (func_0A7150(0) != 0) {
            *(unsigned int *)(link->owner + 0x64) |= 0x200000;
            func_04A5B0(&D_0023E540, o);
            func_07CCA0(o, 1);
        }
        break;
    }
}
