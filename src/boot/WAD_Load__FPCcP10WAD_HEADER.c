/* RAC5 role
 * Symbol: WAD_Load__FPCcP10WAD_HEADER
 * Name: WAD_Load
 * Kind: recovered
 * Subsystem: Files / WAD loading
 * Confidence: high
 * Behavior: Loads a packed WAD file into the buffer of the caller. Tries
 *   again until the load succeeds, then returns 1.
 * Evidence: The boot symbol table names this address. func_01E8CC10 does the
 *   load; its last argument 1 makes the given header address the output. The
 *   parameter types follow the mangled name.
 * Scope: SCUS_976.15, BOOT 0x01E8D090, one placement
 */

/* USA boot 0x01E8D090, 68 bytes. */
typedef struct WAD_HEADER WAD_HEADER;

extern int func_01E8CC10(const char *path, WAD_HEADER **output, unsigned char **arena, int mode);

int WAD_Load__FPCcP10WAD_HEADER(const char *path, WAD_HEADER *header) {
    while (func_01E8CC10(path, &header, 0, 1) == 0) {
        ;
    }
    return 1;
}
