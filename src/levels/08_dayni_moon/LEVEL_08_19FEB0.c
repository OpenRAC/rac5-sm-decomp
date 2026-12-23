/* RAC5 role
 * Symbol: func_19FEB0
 * Name: InitWeaponParticleGroups
 * Kind: descriptive
 * Subsystem: Particles / Weapon effects
 * Confidence: medium
 * Behavior: Looks up the five particle groups that one weapon uses and
 *   stores their numbers. The keys are built from texture numbers of the level
 *   configuration and fixed render bits.
 * Evidence: func_2235E8, func_10A298, func_22BC58 and func_22C9F0 return the
 *   number of a group with a given draw callback. func_1A0020 is the step of
 *   the first group; it belongs to weapon 11 and starts the particles of the
 *   other groups. LEVEL_01:0x17E078 calls this function during the set-up of
 *   the weapon.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19FEB0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19FEB0 */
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
extern struct Src D_002E7040;
extern struct Dst D_003E79D8;
extern void func_1A0020(void *particle);
extern int func_2235E8(unsigned int id, void (*cb)(void *particle));
extern int func_10A298(unsigned int id);
extern int func_22BC58(unsigned int id);
extern int func_22C9F0(unsigned int id);

void func_19FEB0(void)
{
    D_003E79D8.r3C = func_2235E8((D_002E7040.f274 << 16) | 0xA0001059, func_1A0020);
    D_003E79D8.r40 = func_10A298((D_002E7040.f1CC << 16) | 0xC0001044);
    D_003E79D8.r44 = func_22BC58((D_002E7040.f5C << 16) | 0xC0001045);
    D_003E79D8.r48 = func_22BC58((D_002E7040.f0 << 16) | 0xB00010C5);
    D_003E79D8.r4C = func_22C9F0((D_002E7040.f0 << 16) | 0xB8001044);
}
