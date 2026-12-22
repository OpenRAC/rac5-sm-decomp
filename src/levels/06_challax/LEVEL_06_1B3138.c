/* RAC5 role
 * Symbol: func_1B3138
 * Name: ActivateWeaponPickup
 * Kind: inferred
 * Subsystem: Pickup / Weapon pickup
 * Confidence: medium
 * Behavior: Finds the preset whose id equals the id in the configuration
 *   record of the pickup and stores its index. Returns 0 for a bad index or
 *   while the hidden flag is set; the flag is refreshed from the gadget record
 *   of the preset when the global feature byte is on. Otherwise it sets both
 *   timers to 20, starts the two effect parts with their tuning values and
 *   returns 1.
 * Evidence: The class callback is WeaponPickup::activate; func_0235D0 tests
 *   field 0x54 of a gadget record and func_0E48C0 fills an effect record with
 *   random angles and the given floats. The meaning of D_001E506C and of the
 *   two timers is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1B3138; one complete USA placement
 */

/* LEVEL_06.REL:0x1B3138 */
typedef struct Obj Obj;

typedef struct {
    int h_00;
    int w_04;
    int w_08;
    int id_0C;
} Preset;

typedef struct {
    char pad_00[0x20];
    int id_20;
    char pad_24[0x10];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
} Cfg;

typedef struct {
    unsigned char on_00;
    unsigned char sel_01;
} Head;

typedef struct {
    char pad_00[0x1C];
} Emitter;

typedef struct {
    Emitter em_00[2];
    unsigned char b_38;
} Part;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45;
    unsigned char b_46;
    char pad_47[0xD];
    Head *head_54;
    Part *part_58;
    char pad_5C[0x1A];
    unsigned char b_76;
    unsigned char b_77;
};

extern const Preset D_00216C88[5];
extern const float D_00216CE0[2];
extern const float D_00216CE8[2];
extern const float D_00216CF0[2];
extern const float D_00216CF8[2];
extern unsigned char D_001E506C;

extern int func_0235D0(int h, int mode);
extern void func_0E48C0(Emitter *p, float a, float b, float c, float d);

int func_1B3138(Obj *o)
{
    Head *h;
    Part *p;
    int id;
    unsigned int i;
    int s;
    int k;

    id = o->cfg_40->recs_04[o->idx_44].id_20;
    h = o->head_54;
    p = o->part_58;
    h->sel_01 = 0xFF;
    for (i = 0; i < 5; i++) {
        if (D_00216C88[i].id_0C == id) {
            h->sel_01 = i;
            break;
        }
    }
    if (h->sel_01 >= 6)
        return 0;
    s = D_00216C88[h->sel_01].h_00;
    if (D_001E506C != 0) {
        if (h->on_00 != 0 && s != 0 && func_0235D0(s, -1) == 0)
            p->b_38 = 1;
        else
            p->b_38 = 0;
    }
    if (p->b_38 != 0)
        return 0;
    o->b_46 = 0;
    o->b_76 = 0x14;
    o->b_77 = 0x14;
    for (k = 0; k < 2; k++)
        func_0E48C0(&p->em_00[k], D_00216CE0[k], D_00216CE8[k], D_00216CF0[k], D_00216CF8[k]);
    return 1;
}
