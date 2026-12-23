/* RAC5 role
 * Symbol: func_03F880
 * Name: SpawnSlotBurstEffects
 * Kind: descriptive
 * Subsystem: Effects / Object slot burst
 * Confidence: medium
 * Behavior: Reads the position of slot id of the object attached at 0x59C,
 *   replaces its height with the stored height at 0x56C, and spawns four
 *   particles there with a random scale between about 0.067 and 0.083. It then
 *   starts two more effects, one at the same position using the vector at 0x20
 *   of the owner, and one at the owner position with the stored height.
 * Evidence: func_07D6C8 fills the vector for the slot id, func_1C0108 takes
 *   that vector and the configuration D_00220E08 four times, and func_10BA40
 *   and func_10AB28 receive the handles D_001FD5F0 and D_001FD5F8 with their
 *   tables. The event that triggers the burst is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x03F880; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x03F880 */
typedef struct {
    char pad_00[0x20];
    float pos_20[3];
    float x_2C;
    float x_30;
    float pad_34;
    float z_38;
    char pad_3C[0x530];
    float y_56C;
    char pad_570[0x2C];
    void *obj_59C;
} Obj;

extern int D_001FD5F0;
extern int D_001FD5F8;
extern char D_00220E08[];
extern char D_0023E4A0[];
extern char D_0023E4F0[];

extern int rand(void);
extern void func_07D6C8(void *obj, float *vec, int id);
extern void *func_1C0108(float *vec, char *tbl, int flags, float a, float b, float c, float d);
extern void func_10BA40(int a, float *vec, float *pos, char *tbl);
extern void func_10AB28(int a, float *vec, char *tbl, float f0, float f1);

static __inline__ float RandRange(float lo, float range)
{
    return lo + (float)rand() * 4.656612873077393e-10f * range;
}

void func_03F880(Obj *o, int id)
{
    float v[4];
    float w[3];
    unsigned int i;

    v[3] = 1.0f;
    func_07D6C8(o->obj_59C, v, id);
    v[1] = o->y_56C;
    for (i = 0; i < 4; i++) {
        func_1C0108(v, D_00220E08, 0, 0.15000000596046448f,
                    RandRange(0.06666667014360428f, 0.01666666567325592f),
                    0.3490658700466156f, 0.4363323152065277f);
    }
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 11 of 85 words differ */
        func_10BA40(D_001FD5F0, v, o->pos_20, D_0023E4F0);
        w[0] = o->x_30;
        w[2] = o->z_38;
        w[1] = o->y_56C;
        func_10AB28(D_001FD5F8, w, D_0023E4A0, 1.0471975803375244f, 1.483529806137085f);
    } while (0);
}
