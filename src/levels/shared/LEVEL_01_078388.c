/* LEVEL_01:0x078388 -- advances a pulsing scale animation and fills the output scales and values */
typedef struct {
    char pad0[8];
    float f8;
    float fC;
    int w10;
    int w14;
    int w18;
    int w1C;
} Info;

typedef struct {
    Info *info;
    char pad4[8];
    unsigned int state;
    float t;
    char *rec;
    int mode;
    char pad1C[8];
    unsigned char flag;
} Obj;

extern int *func_078CB8(char *record);

void func_078388(Obj *o, float *a, float *b, int *c, int *d)
{
    switch (o->state) {
    case 1:
        o->t += 0.10000001f;
        if (o->t < 0.5f) {
            *a = (o->info->fC * 1.5f - o->info->fC) * (o->t + o->t) + o->info->fC;
            *b = (o->info->f8 * 1.5f - o->info->f8) * (o->t + o->t) + o->info->f8;
            break;
        }
        if (o->t < 1.0f) {
            *a = (o->info->fC - o->info->fC * 1.5f) * ((o->t - 0.5f) + (o->t - 0.5f)) + o->info->fC * 1.5f;
            *b = (o->info->f8 - o->info->f8 * 1.5f) * ((o->t - 0.5f) + (o->t - 0.5f)) + o->info->f8 * 1.5f;
            break;
        }
        o->state = 0;
        o->t = 0;
    case 0:
    case 2:
        *a = o->info->fC;
        *b = o->info->f8;
        break;
    }
    if (o->flag && o->mode == 1) {
        int *r = func_078CB8(o->rec);
        if (r) {
            *a *= *(float *)(r + 1);
            *b *= *(float *)(r + 1);
        }
    }
    if (o->state == 2) {
        *c = 0x77CCCCCC;
        *d = 0x77CCCCCC;
    } else if (o->flag) {
        *c = o->info->w18;
        *d = o->info->w1C;
    } else {
        *c = o->info->w10;
        *d = o->info->w14;
    }
}
