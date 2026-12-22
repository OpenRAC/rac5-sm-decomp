/* RAC5 role
 * Symbol: func_1B1F68
 * Name: UpdateShieldBubble
 * Kind: descriptive
 * Subsystem: Moby / ShieldBubble
 * Confidence: high
 * Behavior: Drops the link when the linked object has either of flag bits 1
 *   and 2 set, and tears the bubble down when no link remains. Otherwise
 *   queues a callback, runs a three-frame timer that steps the hit sequence
 *   down and refreshes the short buffers of the current entry.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the update callback of ShieldBubble. func_07CCA0 is
 *   the teardown of an active object. func_1B2650 updates two alternating
 *   short buffers with a damped sum. While a flag is set, each step copies a
 *   stored point and fills a table with a scaled alpha. The global handle is
 *   written by the class's level_setup callback; its load follows the copy of
 *   the point only when it is declared as an array.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B1F68; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B1F68 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Link {
    char pad00[0x64];
    unsigned int flags_64;
} Link;

typedef struct Ent {
    char pad00[4];
    int w_04;
    char pad08[0x2C];
} Ent;

typedef struct Cls {
    char pad00[4];
    Ent *ents_04;
} Cls;

typedef struct Rec {
    char pad00[0x7C4];
    char s_7C4[0x10];
    Vec3 dst_7D4;
    int flag_7E0;
    int step_7E4;
    float timer_7E8;
    Link *link_7EC;
    char pad7F0[0xC];
    Vec3 src_7FC;
} Rec;

typedef struct Obj {
    char pad00[0x40];
    Cls *cls_40;
    char pad44_;
    char pad45[0x13];
    Rec *rec_58;
} Obj;

extern int D_00211A74[];
extern float D_00230918[];

extern void func_07CCA0(Obj *o, int a);
extern int func_081278(void *arg, void (*cb)(void *), unsigned int key);
extern void func_1B3558(void *p);
extern void func_1B4400(void *a, void *b, float f);
extern void func_1B2650(Obj *o, int a);

static __inline__ void CopyVec(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_1B1F68(Obj *o)
{
    Rec *r;
    float t;
    int n;

    r = o->rec_58;
    if (r->link_7EC != 0) {
        if (r->link_7EC->flags_64 & 6) {
            r->link_7EC = 0;
        }
    }
    if (r->link_7EC == 0) {
        func_07CCA0(o, 1);
        return;
    }
    func_081278(o, func_1B3558, 3);
    n = r->step_7E4;
    if (n != 0) {
        t = r->timer_7E8 - 1.0f;
        r->timer_7E8 = t;
        if (t <= 0.0f) {
            r->step_7E4 = n - 1;
            if (r->flag_7E0 != 0) {
                CopyVec(&r->dst_7D4, &r->src_7FC);
                func_1B4400((void *)D_00211A74[0], r->s_7C4, D_00230918[r->step_7E4]);
            }
            r->timer_7E8 = 3.0f;
        }
    }
    func_1B2650(o, o->cls_40->ents_04[*((unsigned char *)o + 0x44)].w_04);
}
