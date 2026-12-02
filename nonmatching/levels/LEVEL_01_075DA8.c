/* The particle-group callback is exact in LEVEL_01 on pinned / gnu-ee-trial
 * with -quiet -O2 -G0. The other 12 USA placements differ at the single local
 * call at +0x28 under ordinary address-name resolution. Reopen when equivalent
 * placement-local call controls or separately reviewed source bindings are available.
 */
typedef struct ParticleParameters ParticleParameters;

typedef struct ParticleGroup {
    unsigned char pad_00[4];
    struct ParticleGroup *next;
    unsigned char pad_08[0x0C];
    ParticleParameters *parameters;
} ParticleGroup;

extern void func_075AC0(ParticleGroup *node, ParticleParameters *parameters);

void func_075DA8(ParticleGroup *group)
{
    ParticleGroup *node = group->next;

    while (node != group) {
        func_075AC0(node, group->parameters);
        node = node->next;
    }
}
