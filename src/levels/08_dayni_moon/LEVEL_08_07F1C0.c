/* RAC5 role
 * Symbol: func_07F1C0
 * Name: EmitObjectParticle
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: medium
 * Behavior: Emits one particle of group D_0023EF98 bound to an object. It
 *   stores the object, the settings, the object position and a direction, and
 *   derives the rate as 1/30 divided by a duration from the settings. When the
 *   last flag is set it also copies an extra vector and uses the first
 *   duration and half of a settings value, otherwise the second duration and
 *   0.01.
 * Evidence: func_09F6B0 is the named PAR_Emit routine and its result is
 *   filled as a particle record. The accepted caller emits two particles per
 *   event that differ only in the kind byte. The meaning of the kind byte and
 *   of the extra vector is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x07F1C0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x07F1C0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[4];
    float duration_04;
    float duration_08;
    char pad_0C[4];
    float f_10;
} Settings;

typedef struct {
    char pad_00[0x30];
    float pos[3];
} Obj;

typedef struct {
    Obj *owner;
    Settings *settings;
    float pos[3];
    Vec3 dir;
    float extra[3];
    float rate_2C;
    int f_30;
    int f_34;
    float f_38;
    char pad_3C[4];
    unsigned char noExtra_40;
    unsigned char kind_41;
    unsigned char hasExtra_42;
} Particle;

extern int D_0023EF98;
extern void *func_09F6B0(char *record, int index, int extra);

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_07F1C0(Obj *o, Settings *settings, int kind, int hasExtra, const Vec3 *dir, const float *extra)
{
    int id = -1;
    Particle *p;

    p = func_09F6B0((char *)&id, D_0023EF98, 1);
    if (p != 0) {
        p->kind_41 = kind;
        p->noExtra_40 = hasExtra ^ 1;
        p->f_30 = 0;
        p->f_34 = 0;
        p->hasExtra_42 = hasExtra;
        p->settings = settings;
        p->owner = o;
        p->dir = *dir;
        Copy3(p->pos, o->pos);
        if (hasExtra != 0) {
            Copy3(p->extra, extra);
            p->rate_2C = (1.0f / 30.0f) / settings->duration_04;
            p->f_38 = settings->f_10 * 0.5f;
        } else {
            p->rate_2C = (1.0f / 30.0f) / settings->duration_08;
            p->f_38 = 0.01f;
        }
    }
}
