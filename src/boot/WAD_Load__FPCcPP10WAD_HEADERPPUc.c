/* RAC5 role
 * Symbol: WAD_Load__FPCcPP10WAD_HEADERPPUc
 * Name: WAD_Load
 * Kind: recovered
 * Subsystem: Files / WAD loading
 * Confidence: high
 * Behavior: Loads a packed WAD file into an arena or a new allocation and
 *   stores the address of its header. Tries again until the load succeeds,
 *   then returns 1.
 * Evidence: The boot symbol table names this address. func_01E8CC10 does the
 *   load; its last argument 0 asks for memory from the arena or the heap. The
 *   parameter types follow the mangled name.
 * Scope: SCUS_976.15, BOOT 0x01E8D030, one placement
 */

/* USA boot 0x01E8D030, 92 bytes. */
typedef struct WAD_HEADER WAD_HEADER;

extern int func_01E8CC10(const char *path, WAD_HEADER **output, unsigned char **arena, int mode);

int WAD_Load__FPCcPP10WAD_HEADERPPUc(const char *path, WAD_HEADER **output, unsigned char **arena) {
    while (func_01E8CC10(path, output, arena, 0) == 0) {
        ;
    }
    return 1;
}
