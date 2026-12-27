/* RAC5 role
 * Symbol: func_14F848
 * Name: StepHoverMineTimers
 * Kind: descriptive
 * Subsystem: Objects / HoverMine
 * Confidence: high
 * Behavior: Wraps the mine's phase to a 1/25-second interval before adding elapsed time
 *   to the phase and both clocks. Runs the mine update with that phase active.
 * Evidence: func_013040 publishes the phase before UpdateHoverMine. The wrapper then sets
 *   bit 1 in the status word and calls func_013050.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x150B40
 */
struct Rec {
    char pad00[0x50];
    float f50;
    float f54;
    unsigned int w58;
    char pad5C[0xB];
    unsigned char b67;
};

struct Obj {
    char pad00[0x58];
    struct Rec *rec;
    char pad5C[0x14];
    float f70;
};

extern float fmodf(float x, float y);
extern void func_013040(float x);
extern void func_013050(void);
extern void func_14F928(struct Obj *o, float dt);

void func_14F848(struct Obj *o, float dt)
{
    struct Rec *rec;

    rec = o->rec;
    rec->f50 = fmodf(rec->f50, (1.0f / 25.0f));
    o->f70 = o->f70 + dt;
    rec->b67 = 0;
    rec->f50 = rec->f50 + dt;
    rec->f54 = rec->f54 + dt;
    func_013040(rec->f50);
    func_14F928(o, dt);
    rec->w58 = rec->w58 | 2;
    func_013050();
}
