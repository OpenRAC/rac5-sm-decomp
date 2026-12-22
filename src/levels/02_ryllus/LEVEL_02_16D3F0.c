/* RAC5 role
 * Symbol: func_16D3F0
 * Name: AssignAttackPlaces
 * Kind: descriptive
 * Subsystem: Enemies / Group positions
 * Confidence: high
 * Behavior: Sorts the eight slots of a manager that belong to one owner into
 *   an inner and an outer group by two flag bits and measures the bearing of
 *   each target around a center. The inner group gets places on a circle of
 *   radius 1; a member that cannot reach its place and finds no other loses
 *   its inner flag and joins the outer group. The outer group gets places on a
 *   circle of radius 3, and a member without a reachable place is flagged with
 *   bit 8. Every member is sent toward its place.
 * Evidence: func_16E5F8 is the accepted routine that writes points on a
 *   circle, func_16DA40 spreads the angles with a minimum gap, func_0346E8
 *   tests a place and func_033F80 sends the mover there. The use of the two
 *   state bytes at 0x10D and 0x10E is the preferred member of func_16DA40.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16D3F0; one complete USA placement
 */

/* LEVEL_02.REL:0x16D3F0 */
typedef struct {
    char pad_00[0x30];
    float x_30;
    float y_34;
    float z_38;
} Target;

typedef struct {
    Target *target_00;
    void *mover_04;
    char pad_08[0x10];
    unsigned char flags_18;
    char pad_19[2];
    unsigned char owner_1B;
} Slot;

typedef struct {
    Slot slots_00[8];
    char pad_E0[0x2D];
    unsigned char near_10D;
    unsigned char far_10E;
} Manager;

typedef struct {
    float v[4];
} Vec4;

extern Vec4 D_003AB070[];

extern float atan2f(float y, float x);
extern void func_16DA40(float *angles, unsigned int count, unsigned char *preferred, float step);
extern void func_16E5F8(Slot **list, float radius, float *angles, Vec4 *places, unsigned int count, float *center);
extern int func_0346E8(void *mover, Vec4 *place);
extern int func_16D728(Slot *slot, float *angles, unsigned int count, unsigned int index, float *center, float radius);
extern unsigned char func_033F80(void *mover, Vec4 *place, float *from, int flag);

void func_16D3F0(Manager *m, int owner, float *center)
{
    float angA[8];
    Slot *listA[8];
    float angB[8];
    Slot *listB[8];
    unsigned int nA = 0;
    unsigned int nB = 0;
    unsigned int i;
    unsigned int k;
    Slot *s;

    for (i = 0; i < 8; i++) {
        s = &m->slots_00[i];
        if (s->target_00 != 0 && s->owner_1B == owner) {
            float dx = s->target_00->x_30 - center[0];
            float dz = s->target_00->z_38 - center[2];
            if (s->flags_18 & 2) {
                listA[nA] = s;
                angA[nA] = atan2f(dz, dx);
                nA++;
            } else if (s->flags_18 & 1) {
                listB[nB] = s;
                angB[nB] = atan2f(dz, dx);
                nB++;
            }
        }
    }
    func_16DA40(angA, nA, &m->near_10D, 0.5235988f);
    func_16E5F8(listA, 1.0f, angA, D_003AB070, nA, center);
    for (k = 0; k < nA; k++) {
        s = listA[k];
        if (func_0346E8(s->mover_04, &D_003AB070[k]) == 0) {
            if (func_16D728(s, angA, nA, k, center, 1.0f) == 0) {
                s->flags_18 &= ~2;
                listB[nB] = s;
                angB[nB] = angA[k];
                nB++;
                nA--;
                listA[k] = listA[nA];
                angA[k] = angA[nA];
            }
        } else {
            func_033F80(s->mover_04, &D_003AB070[k], &s->target_00->x_30, 0);
        }
    }
    if (nB != 0) {
        func_16DA40(angB, nB, &m->far_10E, 0.2617994f);
        func_16E5F8(listB, 3.0f, angB, D_003AB070, nB, center);
        for (i = 0; i < nB; i++) {
            s = listB[i];
            if (func_0346E8(s->mover_04, &D_003AB070[i]) == 0) {
                if (func_16D728(s, angB, nB, i, center, 3.0f) == 0) {
                    s->flags_18 |= 8;
                }
            }
            func_033F80(s->mover_04, &D_003AB070[i], &s->target_00->x_30, 0);
        }
    }
}
