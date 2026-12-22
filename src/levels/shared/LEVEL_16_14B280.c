/* RAC5 role
 * Symbol: func_14B280
 * Name: CollectActiveSlots
 * Kind: descriptive
 * Subsystem: Multiplayer / Weapon slots
 * Confidence: medium
 * Behavior: Walks the twelve slots of an object and fills one output record
 *   for each slot whose object is still active. For each occupied and unlocked
 *   slot it copies the object position, calls the class update with the time
 *   step unless a slot flag forbids it, and records the slot, its index and
 *   one of two slot values. It also reports the output index that matches the
 *   selected slot, and returns the number of records.
 * Evidence: The update is called through slot 0x1C of the class at 0x40 of
 *   the slot object, and the selected slot is the byte at 0x409. The word at
 *   0x188 must be zero for a slot to be used. The meaning of the two slot
 *   values is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x14B280, LEVEL_17.REL + 0x144358,
 *   LEVEL_18.REL + 0x1499F8 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x14B280 */
struct Ent14B280;

struct Cls14B280 {
    char pad_00[0x1C];
    void (*fn_1C)(struct Ent14B280 *e, float dt);
};
struct Ent14B280 {
    char pad_00[0x30];
    float pos_30[4];
    struct Cls14B280 *p_40;
    char pad_44[0x20];
    unsigned int w_64;
};
struct El14B280 {
    struct Ent14B280 *p_00;
    char pad_04[0x0C];
    float f_10;
    float f_14;
    unsigned char b_18;
    unsigned char b_19;
    char pad_1A[2];
};
struct W14B280 {
    int w_00;
    char pad_04[0x10];
};
struct Obj14B280 {
    struct El14B280 el_00[12];
    char pad_150[0x38];
    struct W14B280 w_188[12];
    char pad_278[0x191];
    unsigned char b_409;
};
struct Rec14B280 {
    struct El14B280 *el_00;
    float v_04[4];
    float f_14;
    int w_18;
    int w_1C;
};

static __inline__ void vcopy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

int func_14B280(struct Obj14B280 *o, struct Rec14B280 *out, unsigned char *sel, float dt)
{
    unsigned char i;
    int n;
    struct El14B280 *el;
    struct Ent14B280 *e;

    n = 0;
    for (i = 0; i < 12; i++) {
        el = &o->el_00[i];
        e = el->p_00;
        if (i == o->b_409) {
            *sel = n;
        }
        if (e != 0) {
            if (o->w_188[i].w_00 == 0) {
                vcopy4(out[n].v_04, e->pos_30);
                if ((el->b_18 & 8) == 0) {
                    e->p_40->fn_1C(e, dt);
                }
                if ((e->w_64 & 0xE) == 0) {
                    out[n].el_00 = el;
                    out[n].w_1C = i;
                    out[n].w_18 = 0;
                    el->b_19 = 0;
                    if (out[n].el_00->b_18 & 1) {
                        out[n].f_14 = o->el_00[i].f_10;
                    } else {
                        out[n].f_14 = o->el_00[i].f_14;
                    }
                    n++;
                }
            }
        }
    }
    return n;
}
