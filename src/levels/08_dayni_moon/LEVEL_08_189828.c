/* USA LEVEL_08.REL [0x189828, 0x189890), 104 bytes exact in an isolated pinned GNU EE link.
 * EnergyBlade class startup caches the initializer result for object setup.
 * The startup dispatcher supplies the class record and discards the return register.
 * Integrate after review of the split owner range and the complete-module link.
 */
extern unsigned int D_002E7040[];
extern int D_00250AFC;
extern unsigned int D_003E6B98;

extern int func_0F8360(unsigned int, unsigned int, unsigned int, unsigned int,
                       unsigned int, unsigned int, unsigned int);

void func_189828(void *entry)
{
    (void)entry;
    D_00250AFC = func_0F8360(11, D_002E7040[0x274 / 4], 0, 0, 0, 1, 1);
    D_003E6B98 = (D_002E7040[0x14C / 4] << 16) | 0x58001444u;
}
