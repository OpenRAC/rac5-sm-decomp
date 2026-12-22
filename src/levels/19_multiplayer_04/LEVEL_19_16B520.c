/* RAC5 role
 * Symbol: func_16B520
 * Name: PositionalSound_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Positional sound
 * Confidence: high
 * Behavior: Per-frame update of a sound object. While the player is inside
 *   its trigger volume it starts the sound: a looping one is started once and
 *   its handle kept, a single one is started and the object is shut down. When
 *   the player leaves the volume, a looping sound is stopped.
 * Evidence: The class table names this callback PositionalSound::update.
 *   func_076698 tests a point against a volume, func_018440 returns the player
 *   position, func_073660 starts a sound with four floats of its record and
 *   func_0737C8 stops it.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x16B520; one complete USA placement
 */

/* LEVEL_19.REL:0x16B520 */
typedef struct {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Item;

typedef struct {
    char pad0[4];
    int w4;
    Item *item8;
    char *wC;
    char pad10[8];
    unsigned char b18;
} Rec;

typedef struct {
    char pad0[0x54];
    Rec *rec;
} Obj;

extern char *func_018440(void);
struct TriggerVolume;
extern int func_076698(const struct TriggerVolume *volume, const float *point);
extern void func_073660(Obj *o, Item *item, char **slot, int a, int b, int c, int d, int e, float f0, float f1, float f2, float f3);
extern void func_06F9A8(Obj *o, int v);
extern void func_0737C8(char *record);

void func_16B520(Obj *o)
{
    Rec *r = o->rec;
    Item *it;

    if (func_076698((const struct TriggerVolume *)r->w4, (const float *)(func_018440())) != 0) {
        if (r->b18 != 0) {
            if (r->wC == 0) {
                char **slot = &r->wC;

                it = r->item8;
                if (it != 0)
                    func_073660(o, it, slot, 0, 0, 0, 0, 1, it->f14, it->f18, it->f1C, it->f20);
            }
        } else {
            it = r->item8;
            if (it != 0)
                func_073660(o, it, 0, 0, 0, 0, 0, 1, it->f14, it->f18, it->f1C, it->f20);
            func_06F9A8(o, 1);
        }
    } else if (r->b18 != 0 && r->wC != 0) {
        func_0737C8(r->wC);
        r->wC = 0;
    }
}
