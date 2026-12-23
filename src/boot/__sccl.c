/* RAC5 role
 * Symbol: __sccl
 * Name: __sccl
 * Kind: recovered
 * Subsystem: C library / Formatted input
 * Confidence: high
 * Behavior: Reads the character class of a scanf format, such as [a-z] or
 *   [^,], and fills a 256-byte table with 1 for every accepted character and 0
 *   for the others, or the reverse after a caret. Returns the format position
 *   after the closing bracket, or the position of the terminator when the
 *   class is not closed.
 * Evidence: The boot symbol table names this address, and __svfscanf calls
 *   it with its character table and the format pointer. A range whose end is
 *   lower than its start is stored as separate characters.
 * Scope: SCUS_976.15, BOOT 0x01EC8170, one placement
 */

/* USA boot 0x01EC8170, 240 bytes. */
char *__sccl(char *table, char *format)
{
    int first;
    int c;                  /* table index, then the character that was just read */
    int accepted;

    first = *format++;
    if (first == '^') {
        accepted = 1;
        first = *format++;
    } else {
        accepted = 0;
    }
    for (c = 0; c < 256; c++)
        table[c] = accepted;
    if (first == 0)
        return format - 1;

    accepted = 1 - accepted;
    for (;;) {
        table[first] = accepted;
read_next:
        c = *format++;
        switch (c) {
        case 0:
            return format - 1;
        case '-':
            c = *format;
            if (c == ']' || c < first) {
                first = '-';
                break;
            }
            format++;
            do {
                table[++first] = accepted;
            } while (first < c);
            goto read_next;
        case ']':
            return format;
        default:
            first = c;
            break;
        }
    }
}
