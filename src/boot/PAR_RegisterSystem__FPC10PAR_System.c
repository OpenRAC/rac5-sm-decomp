/* RAC5 role
 * Symbol: PAR_RegisterSystem__FPC10PAR_System
 * Name: PAR_RegisterSystem
 * Kind: recovered
 * Subsystem: Particles / System table
 * Confidence: high
 * Behavior: Returns the number of a particle system with the same
 *   description. When the table has none, claims a new slot for the
 *   description and returns its number, or -1 when the table is full.
 * Evidence: The boot symbol table names this address. The four words of the
 *   description are compared with each entry behind D_01F695E4. func_01E7A5D0
 *   claims the slot; its second argument is 0 here, so no used slot is taken
 *   over.
 * Scope: SCUS_976.15, BOOT 0x01E7A768, one placement
 */

/* USA boot 0x01E7A768, 188 bytes. */
typedef struct {
    unsigned int descriptor[4];
} PAR_System;

typedef struct {
    PAR_System system;
    unsigned char runtime[24];
} PAR_Entry;

typedef struct {
    PAR_Entry entries[32];
    int count;
} PAR_Table;

extern PAR_Table D_01F695E4;
extern int func_01E7A5D0(const PAR_System *system, int reuse);

int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system) {
    PAR_Entry *entry = D_01F695E4.entries;
    PAR_Entry *end = entry + D_01F695E4.count;
    int index;
    for (; entry != end; ++entry) {
        if (system->descriptor[0] == entry->system.descriptor[0] &&
            system->descriptor[1] == entry->system.descriptor[1] &&
            system->descriptor[2] == entry->system.descriptor[2] &&
            system->descriptor[3] == entry->system.descriptor[3]) {
            break;
        }
    }
    index = entry - D_01F695E4.entries;
    if (index == D_01F695E4.count) {
        return func_01E7A5D0(system, 0);
    }
    return index;
}
