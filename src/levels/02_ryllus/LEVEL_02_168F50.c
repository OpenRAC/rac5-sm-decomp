/* RAC5 role
 * Symbol: func_168F50
 * Name: UpdateClankBot
 * Kind: descriptive
 * Subsystem: Moby / ClankBot
 * Confidence: high
 * Behavior: Updates Clank as a carried bot: follows the height of his
 *   carrier, runs the handler of the current state and the common update.
 * Evidence: It is the registered update callback of the class ClankBot
 *   (config/levels/class_callbacks.tsv). It calls func_16A3D0
 *   (UpdateAttachedAttacker), func_16AA98 (UpdateFallOntoPath), func_16ACE8
 *   (EnterSelectedState), func_16AD20 (FlagAndEnterSelectedState). Its case
 *   table has 26 entries. The meaning of the single states is read from the
 *   called functions only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x168F50; one complete USA placement
 */

/* LEVEL_02.REL:0x168F50 */
struct ClankVars {
    char pad00[0x54];
    struct Moby *carrier;
    float height;
};

struct Moby {
    char pad00[0x34];
    float y;
    char pad38[0xD];
    unsigned char state;
    char pad46[0x12];
    struct ClankVars *data;
};

extern void func_169C48(void);
extern void func_169C50(void);
extern void func_169C58(struct Moby *moby);
extern void func_169C78(struct Moby *moby);
extern void func_169CE0(struct Moby *moby);
extern void func_169EF8(struct Moby *moby);
extern void func_169F30(struct Moby *moby);
extern void func_16A0E0(struct Moby *moby);
extern void func_16A3D0(struct Moby *moby);
extern void func_16A570(struct Moby *moby);
extern void func_16A7A0(struct Moby *moby);
extern void func_16A830(struct Moby *moby);
extern void func_16A910(struct Moby *moby);
extern void func_16AA98(struct Moby *moby);
extern void func_16ACE8(struct Moby *moby);
extern void func_16AD20(struct Moby *moby);
extern void func_16AD60(struct Moby *moby);
extern void func_16AD80(struct Moby *moby);
extern void func_16AEF0(struct Moby *moby);

void func_168F50(struct Moby *moby)
{
    struct ClankVars *data = moby->data;
    float height;

    if (data->carrier != 0) {
        height = data->carrier->y;
        moby->y += height - data->height;
        data->height = height;
    }
    switch (moby->state) {
    case 0:
        ((void (*)(struct Moby *moby))func_169C48)(moby);
        break;
    case 1:
        ((void (*)(struct Moby *moby))func_169C50)(moby);
        break;
    case 3:
        func_169C58(moby);
        break;
    case 6:
        func_169C78(moby);
        break;
    case 7:
        func_169CE0(moby);
        break;
    case 8:
        func_169EF8(moby);
        break;
    case 11:
        func_169F30(moby);
        break;
    case 12:
        func_16A0E0(moby);
        break;
    case 13:
        func_16A3D0(moby);
        break;
    case 16:
        func_16A570(moby);
        break;
    case 17:
        func_16A7A0(moby);
        break;
    case 18:
        func_16A830(moby);
        break;
    case 20:
        func_16A910(moby);
        break;
    case 21:
        func_16AA98(moby);
        break;
    case 22:
        func_16ACE8(moby);
        break;
    case 23:
        func_16AD20(moby);
        break;
    case 24:
        func_16AD60(moby);
        break;
    case 25:
        func_16AD80(moby);
        break;
    }
    if (moby->state != 0) {
        func_16AEF0(moby);
    }
}
