/* USA LEVEL_18.REL copy of the LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_143020.c
   (LEVEL_16.REL 0x143020, matched in PR #477), placed at 0x13E910. Calls and data
   use this module's local addresses. */
typedef struct {
    char pad00[0x14];
    float val_14;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char state_45;
    unsigned char sub_46;
    char pad47[0x11];
    Rec *rec_58;
    char pad5C[8];
    unsigned int flags_64;
    int w68;
    char pad6C[4];
    float spin_70;
} Obj;

extern int D_001D42F8;
extern const int D_001D42FC;
extern float D_001D4304[];
extern float D_001D430C[];
extern int rand(void);

void func_143020(Obj *o, int mode)
{
    Rec *r;
    float lo;
    float span;
    float k;
    float range;
    float sp;

    switch (mode) {
    case 1:
        range = 4.0f;
        o->flags_64 |= 0x40;
        o->w68 = D_001D42F8;
        o->spin_70 = (float)rand() * 4.656613e-10f * range + 2.0f;
        break;
    case 3:
        r = o->rec_58;
        k = 4.656613e-10f;
        o->flags_64 |= 0x40;
        sp = (float)rand() * k + 0.5f;
        o->w68 = D_001D42FC;
        o->sub_46 = 1;
        o->spin_70 = sp;
        lo = D_001D4304[0];
        span = D_001D430C[0] - lo;
        r->val_14 = lo + span * ((float)rand() * k);
        break;
    default:
        break;
    }
    o->state_45 = mode;
}
