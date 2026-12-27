/* RAC5 role
 * Symbol: func_1E3378
 * Name: CheckDayniTriggers
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Requests entry 5865 after two ordered volume checks or when the second
 *   counter reaches ten. A count of six or target type three cancels the volume sequence.
 * Evidence: func_027AF8 distinguishes the two successes with values five and six. Success
 *   sets 0x40 and cancellation sets 0x80.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1E4880
 */
struct TriggerVolume;
typedef struct { char pad00[0x30]; float pos[3]; } Pos;
typedef struct { char pad00[0x59C]; Pos *p59C; } Player;
typedef struct { char pad00[0x45]; unsigned char kind; } Target;
typedef struct { struct TriggerVolume *v0; struct TriggerVolume *v4; Target *t8; } Vols;
typedef struct { char pad00[0x54]; Vols *vols; } Ctl;
typedef struct {
    char pad00[9];
    unsigned char b09;
    unsigned char b0A;
    char pad0B[2];
    unsigned char state;
    unsigned char b0E;
} State;

extern State D_002801B0;
extern Player D_002843D0;
extern int D_00274A78;
extern int func_08C780(const struct TriggerVolume *volume, const float *point);
extern void func_0C3E58(int *p, int n);
extern void func_027AF8(int a, int b, int c);

void func_1E3378(Ctl *c)
{
    Vols *v = c->vols;
    Player *pl = &D_002843D0;

    switch (D_002801B0.state) {
    case 0:
    case 0x40:
    case 0x80:
        break;
    case 1:
        if (func_08C780(v->v0, pl->p59C->pos)) {
            D_002801B0.state = 2;
        }
        break;
    case 2:
        if (D_002801B0.b09 >= 6 || v->t8->kind == 3) {
            D_002801B0.state = 0x80;
        } else if (func_08C780(v->v4, pl->p59C->pos)) {
            func_0C3E58(&D_00274A78, 0x16E9);
            func_027AF8(0x7A, 0xFF, 5);
            D_002801B0.state = 0x40;
        }
        break;
    }
    if ((unsigned int)(D_002801B0.b0E - 1) < 0x3F) {
        if (D_002801B0.b0A >= 10) {
            func_0C3E58(&D_00274A78, 0x16E9);
            func_027AF8(0x7A, 0xFF, 6);
            D_002801B0.b0E = 0x40;
        }
    }
}
