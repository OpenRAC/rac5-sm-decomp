/* RAC5 role
 * Symbol: func_1833E8
 * Name: UpdateProximityTint
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Delays fade transitions and applies a tint to the attached parts.
 * Evidence: Two delay tests use 25 frames and the loop checks twelve part pointers.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x184720
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad_00[0x68];
    unsigned int tint_68;
} Part;

typedef struct {
    Part *part_00;
    char pad_04[0x18];
} Slot;

typedef struct {
    Slot slots_000[12];
    char pad_150[0xB];
    unsigned char delay_15B;
} Node;

typedef struct {
    void *a;
    void *b;
} Links;

typedef struct {
    char pad_00[0x45];
    unsigned char state_45;
    char pad_46[0xE];
    Links *links_54;
    Node *node_58;
    char pad_5C[0x14];
    float fade_70;
} Obj;

extern char D_002843D0[];
struct TriggerVolume;
extern int func_08C780(const struct TriggerVolume *volume, const float *point);
extern void func_1855E8(Obj *o);
extern void func_185588(Obj *o);
extern void func_185520(Node *n, int a, int b);

void func_1833E8(Obj *o)
{
    Links *l;
    Node *n;
    Slot *s;
    Slot *end;
    float *pos;
    char *g;
    int in;
    unsigned int c;

    l = o->links_54;
    n = o->node_58;
    if (l->a == 0) {
        return;
    }
    g = D_002843D0;
    pos = (float *)(g + 0x30);
    in = func_08C780((const struct TriggerVolume *)l->a, pos);
    if (in == 0 && l->b != 0) {
        in = func_08C780((const struct TriggerVolume *)l->b, pos);
    }
    if (o->state_45 == 0) {
        if (in != 0) {
            func_1855E8(o);
        } else {
            func_185588(o);
        }
        return;
    }
    if (in != 0) {
        if (o->state_45 == 2 || o->state_45 == 4) {
            if (++n->delay_15B >= 25) {
                o->state_45 = 3;
                func_185520(n, 0, 1);
                n->delay_15B = 0;
            }
        } else {
            n->delay_15B = 0;
        }
    } else {
        if (o->state_45 == 1 || o->state_45 == 3) {
            if (++n->delay_15B >= 25) {
                o->state_45 = 4;
                func_185520(n, 0, 1);
                n->delay_15B = 0;
            }
        } else {
            n->delay_15B = 0;
        }
    }
    if (o->state_45 == 3) {
        o->fade_70 = o->fade_70 + (8.5f * STEP);
        if (o->fade_70 >= 255.0f) {
            func_1855E8(o);
        }
    } else if (o->state_45 == 4) {
        o->fade_70 = o->fade_70 - (8.5f * STEP);
        if (o->fade_70 <= 0.0f) {
            func_185588(o);
        }
    }
    if ((unsigned int)(o->state_45 - 3) < 2) {
        c = ((int)(o->fade_70 + 0.5f) << 24) | 0xFFFFFF;
        s = n->slots_000;
        end = s + 12;
        do {
            if (s->part_00 != 0) {
                s->part_00->tint_68 = c;
            }
            s++;
        } while (s < end);
    }
}
