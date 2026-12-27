/* RAC5 role
 * Symbol: func_1A56D0
 * Name: HandleProximityPrompt
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Changes animation when the player crosses the eight unit boundary. While
 *   active within 2.5 units, shows text 0x1627 and accepts input for action 14.
 * Evidence: The distance test uses only X and Z. Input bit 0x1000 gates the action
 *   call.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1A6B78
 */
typedef struct Obj {
    char pad_00[0x30];
    float x;
    char pad_34[4];
    float z;
    char pad_3C[0x45 - 0x3C];
    unsigned char state;
} Obj;

typedef struct Player {
    char pad_00[0x30];
    float x;
    char pad_34[4];
    float z;
} Player;

extern Player D_0024AA40;
extern void func_07EE90(void *obj, int id, int a, int b, float f, float g);
extern char *func_1354B0(int id);
extern void func_0B7508(int a, void *b, void *c, int d);
extern unsigned int func_08A058(int a);
extern int func_0BE460(int a, int b);

void func_1A56D0(Obj *o)
{
    float dx;
    float dz;
    float d2;

    dx = D_0024AA40.x - o->x;
    dz = D_0024AA40.z - o->z;
    d2 = dx * dx + dz * dz;
    if (o->state == 0) {
        if (d2 < 64.0f) {
            o->state = 1;
            func_07EE90(o, 0, 0, 1, 0.2f, 0.0f);
        }
    } else if (64.0f <= d2) {
        o->state = 0;
        func_07EE90(o, 1, 0, 1, 0.2f, 0.0f);
    } else if (d2 <= 6.25f) {
        func_0B7508(0, func_1354B0(0x1627), 0, 0);
        if (func_08A058(2) & 0x1000) {
            func_0BE460(0xE, 0);
        }
    }
}
