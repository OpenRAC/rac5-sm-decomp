/* RAC5 role
 * Symbol: func_18A718
 * Name: InitWeaponParticleGroups
 * Kind: descriptive
 * Subsystem: Particles / Weapon effects
 * Confidence: medium
 * Behavior: Looks up the five particle groups that one weapon uses and
 *   stores their numbers. The keys are built from texture numbers of the level
 *   configuration and fixed render bits.
 * Evidence: func_1EE5F8, func_0FF650, func_1FB080 and func_1FBE18 return the
 *   number of a group with a given draw callback. func_18A888 is the step of
 *   the first group; it belongs to weapon 11 and starts the particles of the
 *   other groups. LEVEL_01:0x17E078 calls this function during the set-up of
 *   the weapon.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x18A718; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x18A718 */
struct Src {
    unsigned int f0;
    char pad4[0x58];
    unsigned int f5C;
    char pad60[0x16C];
    unsigned int f1CC;
    char pad1D0[0xA4];
    unsigned int f274;
};
struct Dst {
    char pad0[0x3C];
    int r3C;
    int r40;
    int r44;
    int r48;
    int r4C;
};
extern struct Src D_002AD6C0;
extern struct Dst D_003AC408;
extern void func_18A888(void *particle);
extern int func_1EE5F8(unsigned int id, void (*cb)(void *particle));
extern int func_0FF650(unsigned int id);
extern int func_1FB080(unsigned int id);
extern int func_1FBE18(unsigned int id);

void func_18A718(void)
{
    D_003AC408.r3C = func_1EE5F8((D_002AD6C0.f274 << 16) | 0xA0001059, func_18A888);
    D_003AC408.r40 = func_0FF650((D_002AD6C0.f1CC << 16) | 0xC0001044);
    D_003AC408.r44 = func_1FB080((D_002AD6C0.f5C << 16) | 0xC0001045);
    D_003AC408.r48 = func_1FB080((D_002AD6C0.f0 << 16) | 0xB00010C5);
    D_003AC408.r4C = func_1FBE18((D_002AD6C0.f0 << 16) | 0xB8001044);
}
