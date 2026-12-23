/* RAC5 role
 * Symbol: func_17FC78
 * Name: InitWeaponParticleGroups
 * Kind: descriptive
 * Subsystem: Particles / Weapon effects
 * Confidence: medium
 * Behavior: Looks up the five particle groups that one weapon uses and
 *   stores their numbers. The keys are built from texture numbers of the level
 *   configuration and fixed render bits.
 * Evidence: func_1E7798, func_0FE190, func_1EFE08 and func_1F0BA0 return the
 *   number of a group with a given draw callback. func_17FDE8 is the step of
 *   the first group; it belongs to weapon 11 and starts the particles of the
 *   other groups. LEVEL_01:0x17E078 calls this function during the set-up of
 *   the weapon.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x17FC78; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x17FC78 */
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
extern struct Src D_002A11C0;
extern struct Dst D_0039FEE0;
extern void func_17FDE8(void *particle);
extern int func_1E7798(unsigned int id, void (*cb)(void *particle));
extern int func_0FE190(unsigned int id);
extern int func_1EFE08(unsigned int id);
extern int func_1F0BA0(unsigned int id);

void func_17FC78(void)
{
    D_0039FEE0.r3C = func_1E7798((D_002A11C0.f274 << 16) | 0xA0001059, func_17FDE8);
    D_0039FEE0.r40 = func_0FE190((D_002A11C0.f1CC << 16) | 0xC0001044);
    D_0039FEE0.r44 = func_1EFE08((D_002A11C0.f5C << 16) | 0xC0001045);
    D_0039FEE0.r48 = func_1EFE08((D_002A11C0.f0 << 16) | 0xB00010C5);
    D_0039FEE0.r4C = func_1F0BA0((D_002A11C0.f0 << 16) | 0xB8001044);
}
