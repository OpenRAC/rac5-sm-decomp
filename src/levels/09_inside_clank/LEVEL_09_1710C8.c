/* RAC5 role
 * Symbol: func_1710C8
 * Name: InitWeaponParticleGroups
 * Kind: descriptive
 * Subsystem: Particles / Weapon effects
 * Confidence: medium
 * Behavior: Looks up the five particle groups that one weapon uses and
 *   stores their numbers. The keys are built from texture numbers of the level
 *   configuration and fixed render bits.
 * Evidence: func_1C85A8, func_0FA730, func_1D0C18 and func_1D19B0 return the
 *   number of a group with a given draw callback. func_171238 is the step of
 *   the first group; it belongs to weapon 11 and starts the particles of the
 *   other groups. LEVEL_01:0x17E078 calls this function during the set-up of
 *   the weapon.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1710C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1710C8 */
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
extern struct Src D_0027F540;
extern struct Dst D_0037E158;
extern void func_171238(void *particle);
extern int func_1C85A8(unsigned int id, void (*cb)(void *particle));
extern int func_0FA730(unsigned int id);
extern int func_1D0C18(unsigned int id);
extern int func_1D19B0(unsigned int id);

void func_1710C8(void)
{
    D_0037E158.r3C = func_1C85A8((D_0027F540.f274 << 16) | 0xA0001059, func_171238);
    D_0037E158.r40 = func_0FA730((D_0027F540.f1CC << 16) | 0xC0001044);
    D_0037E158.r44 = func_1D0C18((D_0027F540.f5C << 16) | 0xC0001045);
    D_0037E158.r48 = func_1D0C18((D_0027F540.f0 << 16) | 0xB00010C5);
    D_0037E158.r4C = func_1D19B0((D_0027F540.f0 << 16) | 0xB8001044);
}
