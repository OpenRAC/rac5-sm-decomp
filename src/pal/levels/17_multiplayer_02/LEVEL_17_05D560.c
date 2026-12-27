/* RAC5 role
 * Symbol: func_05D560
 * Name: UpdateAnimationLayer
 * Kind: descriptive
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Consume the player's request, fade out an unused layer or bind the requested
 *   clip. Switch to a queued clip if the next 1/25 s step reaches the current limit.
 * Evidence: func_03A3F0 calls this each frame. A changed binding goes through func_07DE00
 *   and func_07DDC0. Forced changes skip the usual 0.1 blend. The layer's purpose is
 *   unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x05D690
 */
typedef struct {
    char pad_00[8];
    float f_08;
    char pad_0C[0x20];
    float t_B4;
    char pad_B8[0x10];
} Anim;

typedef struct {
    char pad_00[0x28];
    float limit_28;
} Limit;

typedef struct {
    char pad_00[8];
    float f_08;
    char pad_0C[0xA4];
    Limit *lim_B0;
    float t_B4;
} Sub;

typedef struct {
    char pad_00[8];
    char **tab_08;
    char pad_0C[0x28];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
} Cfg;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[3];
    Sub *sub_48;
} Owner;

typedef struct {
    char pad_000[0x370];
    int w_370;
    int w_374;
    char *w_378;
    int id_37C;
    int cur_380;
    int next_384;
    int cnt_388;
    int want_38C;
    unsigned char on_390;
    unsigned char req_391;
    char pad_392[0x20A];
    Owner *owner_59C;
} Obj;

extern void func_07AA48(char *p, int a, float f);
extern int func_07DE00(int s, void *a);
extern void func_07DE58(void *a, int n);
extern int func_07DDC0(int s, void *a);
extern int func_07BC00(char *p, void *q);
extern void func_07DE80(void *a, void *b, float x, float y);

void func_05D560(Obj *o, int force)
{
    int req;
    int id;
    int changed;
    int id2;
    void *fx;
    Sub *sub;
    int hard;

    req = o->req_391;
    o->req_391 = 0;
    if (req == 0 || o->cur_380 == 0xFFFF) {
        if (o->on_390 != 0 && o->w_378 != 0) {
            o->on_390 = 0;
            o->cur_380 = 0xFFFF;
            o->next_384 = 0xFFFF;
            func_07AA48(o->w_378 + 0x14, 1, 0.10000000149011612f);
        }
        return;
    }
    id = o->cur_380;
    hard = force;
    changed = 0;
    if (hard == 0) {
        if (o->on_390 == 0) {
            o->id_37C = id;
            changed = 1;
        } else if (o->id_37C != id) {
            o->id_37C = id;
            changed = 1;
        } else if (o->cnt_388 != o->want_38C) {
            o->id_37C = id;
            changed = 1;
        }
    } else {
        o->id_37C = id;
        changed = 1;
    }
    o->on_390 = 1;
    if (changed == 0) {
        id2 = o->next_384;
        if (id2 != 0xFFFF) {
            sub = o->owner_59C->sub_48;
            if (sub->lim_B0->limit_28 <= sub->t_B4 + sub->f_08 * (1.0f / 25.0f)) {
                o->cur_380 = id2;
                hard = 1;
                o->id_37C = id2;
                changed = 1;
                o->next_384 = 0xFFFF;
            }
        }
        if (changed == 0) {
            return;
        }
    }
    fx = &o->w_370;
    if (o->want_38C != o->cnt_388) {
        o->cnt_388 = o->want_38C;
        func_07DE00((int)o->owner_59C->sub_48, fx);
        func_07DE58(fx, (unsigned char)o->cnt_388);
        func_07DDC0((int)o->owner_59C->sub_48, fx);
    }
    func_07BC00(o->owner_59C->cfg_40->recs_04[o->owner_59C->idx_44].tab_08[0] + (o->id_37C << 6), (char *)o->owner_59C->sub_48 + 0xAC);
    if (hard != 0) {
        func_07DE80(fx, (char *)o->owner_59C->sub_48 + 0xAC, 0.0f, -1.0f);
        return;
    }
    func_07DE80(fx, (char *)o->owner_59C->sub_48 + 0xAC, 0.0f, 0.0f);
    func_07AA48(o->w_378 + 0x14, 0, 0.10000000149011612f);
}
