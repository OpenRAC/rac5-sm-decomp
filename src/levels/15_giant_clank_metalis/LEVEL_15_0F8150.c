/* RAC5 role
 * Symbol: func_0F8150
 * Name: ParticlePool_Update
 * Kind: descriptive
 * Subsystem: Lightweight effects / Particles
 * Confidence: medium
 * Behavior: Clears the reference counts and the list of animations in use,
 *   then walks every block of particles. A particle whose age times rate
 *   exceeds 1 is released and replaced by the last record of the block; the
 *   others age by one thirtieth of a second and move by their velocity. Each
 *   surviving particle adds a reference to its animation, which joins the list
 *   on its first use. Block counts are written back and every listed animation
 *   is advanced once.
 * Evidence: func_13B2B8 passes a thirtieth of a second and the listed object
 *   to an update routine, func_0F8130 releases the object referenced at +0x44
 *   of the particle, and func_13BA10 refreshes that reference in some cases.
 *   The loop assumes that a block is never empty. The two fields tested before
 *   the refresh are not identified.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F8150, LEVEL_21.REL + 0x0F8150; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F8150 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Anim Anim;

struct Anim {
    char pad_000[0x18];
    int unk_018;
    char pad_01C[0xB0];
    int unk_0CC;
    char pad_0D0[0x44];
    int refs;
    Anim *next;
};

typedef struct {
    char pad_00[0x24];
    Vec3 pos;
    Vec3 velocity;
    float age;
    float rate;
    Anim *anim;
} Particle;

typedef struct Block {
    struct Block *next;
    char pad_04[0x08];
    Particle *particles;
    int count;
} Block;

typedef struct {
    Anim *head;
} AnimList;

typedef struct {
    char pad_00[0x08];
    Block *blocks;
    char pad_0C[0x30];
    char anim_source[0x08];
    AnimList anims;
} Pool;

extern void func_0F8130(char *particle);
extern void func_13BA10(int source, int *slot);
extern void func_13B2B8(void *anim);

static __inline__ void ResetAnims(AnimList *list)
{
    Anim *anim;

    for (anim = list->head; anim != 0; anim = anim->next) {
        anim->refs = 0;
    }
    list->head = 0;
}

static __inline__ void UseAnim(AnimList *list, int source, Anim **slot)
{
    Anim *anim = *slot;

    if (anim->unk_0CC != 0 && anim->unk_018 == 0) {
        func_13BA10(source, (int *)slot);
        anim = *slot;
    }
    if (anim->refs != 0) {
        anim->refs++;
    } else {
        anim->refs = 1;
        anim->next = list->head;
        list->head = anim;
    }
}

static __inline__ void AdvanceAnims(AnimList *list)
{
    Anim *anim;

    for (anim = list->head; anim != 0; anim = anim->next) {
        func_13B2B8(anim);
    }
}

void func_0F8150(Pool *pool)
{
    Block *block;
    Particle *particle;
    Particle *end;

    ResetAnims(&pool->anims);
    for (block = pool->blocks; block != 0; block = block->next) {
        particle = block->particles;
        end = particle + block->count;
        do {
            if (particle->age * particle->rate > 1.0f) {
                func_0F8130((char *)particle);
                end--;
                if (particle != end) {
                    *particle = *end;
                }
            } else {
                particle->age += 0.03333333507180214f;
                particle->pos.x += particle->velocity.x * 0.03333333507180214f;
                particle->pos.y += particle->velocity.y * 0.03333333507180214f;
                particle->pos.z += particle->velocity.z * 0.03333333507180214f;
                UseAnim(&pool->anims, (int)pool->anim_source, &particle->anim);
                particle++;
            }
        } while (particle != end);
        block->count = end - block->particles;
    }
    AdvanceAnims(&pool->anims);
}
