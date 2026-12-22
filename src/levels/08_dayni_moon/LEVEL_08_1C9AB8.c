/* RAC5 role
 * Symbol: func_1C9AB8
 * Name: HandleContactWithAcceptedHitClasses
 * Kind: descriptive
 * Subsystem: Collision / Contact handler
 * Confidence: medium
 * Behavior: Contact handler for an object whose done byte at 0x45 is zero.
 *   It reads the class hash of the touching object and decides whether the
 *   contact is an accepted hit; an accepted hit runs func_1C9868, any other
 *   contact plays the object's positional sound when the motion against the
 *   contact normal is below -1/15. It always returns 0.
 * Evidence: func_1C9868 spawns the impact effects and sound of the object;
 *   func_187168 and func_16D8C0 are threshold tests on the touching object's
 *   state. The original names behind the four class hashes and the exact
 *   meaning of the state value 3 are still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C9AB8; one complete USA placement
 */

/* LEVEL_08.REL:0x1C9AB8 */
typedef struct { char pad00[0x24]; int classHash; } ClassInfo;
typedef struct { char pad00[0x8]; float speed; } Motion;
typedef struct { char pad00[0x3E]; unsigned char state; } Control;
typedef struct { char pad00[0x40]; ClassInfo *info; char pad44[0x4]; Motion *motion; char pad4C[0xC]; Control *control; } Visitor;
typedef struct { char pad00[0x30]; float position[3]; char pad3C[0x9]; unsigned char done; } Target;
typedef struct { char pad00[0x8]; float normalX; float normalY; float scale; } Contact;

extern float D_00279148;
extern void *D_00252060;
extern unsigned int D_0023CB38;

extern int func_187168(Visitor *visitor);
extern int func_16D8C0(Visitor *visitor);
extern void func_1C9868(Target *target, Visitor *visitor, float *direction);
extern int SND_PlayPositionalSound(void *sound, float *position, float unused, void *out, unsigned int id)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static __inline__ int IsChargeHit(Visitor *visitor)
{
    return visitor->control->state == 3 && D_00279148 <= visitor->motion->speed;
}

static __inline__ int IsAcceptedHit(Visitor *visitor)
{
    int hit = 0;
    int classHash = visitor->info->classHash;

    if (classHash == 0x5A59F5CB || classHash == 0xCF5F16FF) {
        hit = IsChargeHit(visitor);
    } else if (classHash == 0x34BED4A8) {
        hit = func_187168(visitor);
    } else if (classHash == 0xA1B8379C) {
        hit = func_16D8C0(visitor);
    }
    return hit;
}

int func_1C9AB8(Target *target, Visitor **visitor, Contact *contact, float *velocity, float *direction)
{
    if (!target->done) {
        if (IsAcceptedHit(*visitor)) {
            func_1C9868(target, *visitor, direction);
            return 0;
        }
        if (contact->scale * (contact->normalX * velocity[0] + contact->normalY * velocity[1]) <= -0.06666667f) {
            SND_PlayPositionalSound(D_00252060, target->position, 0.0f, 0, D_0023CB38);
        }
    }
    return 0;
}
