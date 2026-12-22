/* RAC5 role
 * Symbol: func_0D4D38
 * Name: HashFormattedName
 * Kind: descriptive
 * Subsystem: Resources / Name hash
 * Confidence: high
 * Behavior: Formats a name with its arguments into a 256-byte buffer and
 *   returns the given hash value continued over that text.
 * Evidence: vsnprintf receives the saved argument registers, and func_0D4C70
 *   continues a CRC32 over a string. Accepted code passes a start value, a
 *   name pattern and an index and compares the result with stored ids.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D4D38, LEVEL_21.REL + 0x0D4D38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D4D38 */
typedef char *va_list;

/* The two lines <stdarg.h> would define: the six saved argument registers after the named ones start 0x30 bytes below the next argument. */
#define va_start(AP, LASTARG) \
    (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x30))
#define va_end(AP)

extern int vsnprintf(char *buffer, unsigned int size, const char *format, va_list args);
extern unsigned int func_0D4C70(unsigned int crc, const unsigned char *text);

unsigned int func_0D4D38(unsigned int crc, const char *format, ...)
{
    char text[256];
    va_list args;

    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    return func_0D4C70(crc, (const unsigned char *)text);
}
