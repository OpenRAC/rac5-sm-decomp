/* LEVEL_03:0x13C568 -- placement copy of LEVEL_01_13E158.c: picks a default 2-float value for the record, then scans the active list for an entry whose hit test passes and copies its pair. */

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    void *p_08;
    void *p_0C;
} Hit;

typedef struct {
    char pad_00[0x54];
    Hit *hit_54;
    char pad_58[0xC];
    unsigned int flags_64;
    char pad_68[0x18];
} Elem;

typedef struct {
    char pad_00[0xC];
    Elem *base_0C;
    char pad_10[0x20];
    int count_30;
} Cont;

typedef struct {
    char pad_00[0xD8];
    Vec2 pos_D8;
} Rec;

typedef struct {
    char pad_00[0x30];
    float pos_30[3];
    char pad_3C[0x1C];
    Rec *rec_58;
} Obj;

extern Vec2 D_00234398;
extern Vec2 D_002343A0;
extern Cont *D_0021F790;
extern int func_138698(Obj *o);
struct TriggerVolume;
extern int func_084588(const struct TriggerVolume *volume, const float *point);
extern int func_1D68A8(void *a, float *p);

int func_13C568(Obj *o)
{
    Rec *r;
    Cont *cn;
    Elem *e;
    Elem *end;
    Hit *h;
    void *a;
    void *b;
    float *p;

    r = o->rec_58;
    if (func_138698(o) != 0) {
        r->pos_D8 = D_002343A0;
    } else {
        r->pos_D8 = D_00234398;
    }
    cn = D_0021F790;
    if (cn == 0) {
        return 0;
    }
    p = o->pos_30;
    end = cn->base_0C + cn->count_30;
    for (e = cn->base_0C; e != end; e++) {
        if (e->flags_64 & 1) {
            h = e->hit_54;
            a = h->p_08;
            b = h->p_0C;
            if ((a != 0 && func_084588((const struct TriggerVolume *)a, p) != 0) || (b != 0 && func_1D68A8(b, p) != 0)) {
                r->pos_D8.x = h->x;
                r->pos_D8.y = h->y;
                return 1;
            }
        }
    }
    return 0;
}
