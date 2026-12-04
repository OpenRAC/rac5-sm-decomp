/* USA LEVEL_08.REL [0x19EFE0, 0x19F04C), 108 bytes exact in an isolated pinned GNU EE link.
 * Lamp class startup builds the shared shrapnel pool from the class record at +0x04.
 * The startup dispatcher discards the return register. Its other init slot returns status.
 * Integrate with the Lamp configuration type and reviewed split range in the complete-module link.
 */
struct Src;
struct LampConfig;
struct Pool;

extern struct LampConfig D_003E6E30;
extern struct Pool D_003E6EB0;
extern unsigned int D_002E705C;
extern int D_003E6EAC;

extern void func_03B1F8(char *item);
extern void func_03BC20(void *output, struct Src *source, void *item);

void func_19EFE0(void *entry)
{
    func_03B1F8((char *)&D_003E6E30);
    func_03BC20(&D_003E6EB0, *(struct Src **)((char *)entry + 4), &D_003E6E30);
    D_003E6EAC = (D_002E705C << 16) | 0xC0007044u;
}
