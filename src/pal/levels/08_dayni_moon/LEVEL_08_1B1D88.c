/* RAC5 role
 * Symbol: func_1B1D88
 * Name: ActivateLunaGroup
 * Kind: descriptive
 * Subsystem: Moby / LunaBoss
 * Confidence: medium
 * Behavior: Puts each object in the selected Luna boss group into state one, then enters
 *   substate two with a timer of 18.
 * Evidence: D_0026F818 supplies the count and indices into the ID array.
 *   UpdateLunaBossClosingPhase calls this routine and func_189638 sets each state byte.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B3228
 */
struct Ent {
    unsigned int *p_00;
    unsigned int w_04;
};

struct P {
    char pad_00[0x104];
    unsigned char b_104;
    char pad_105[0x1DC - 0x105];
    unsigned int ids[1];
};

struct Obj {
    char pad_00[0x46];
    unsigned char b_46;
    char pad_47[0x58 - 0x47];
    struct P *p_58;
    char pad_5c[0x70 - 0x5C];
    float f_70;
};

extern struct Ent D_0026F818[];
extern void func_189638(unsigned int a);

void func_1B1D88(struct Obj *o)
{
    struct P *p;
    struct Ent *e;
    unsigned int s;
    unsigned int idx;

    p = o->p_58;
    idx = p->b_104 - 1;
    e = &D_0026F818[idx];
    for (s = 0; s < e->w_04; s++) {
        func_189638(p->ids[e->p_00[s]]);
    }
    o->b_46 = 2;
    o->f_70 = 18.0f;
}
