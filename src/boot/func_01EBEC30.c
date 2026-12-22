/* RAC5 role
 * Symbol: func_01EBEC30
 * Name: UppercasePath
 * Kind: descriptive
 * Subsystem: Hard disk / Path names
 * Confidence: high
 * Behavior: Converts the letters a to z of a path to upper case in place.
 * Evidence: The disk driver code that follows hdddrvRegisterDevice calls this
 *   body on writable copies of its paths. func_01EBEC68, the next body,
 *   converts the slashes of the same paths.
 * Scope: SCUS_976.15, BOOT 0x01EBEC30, one placement
 */

/* USA boot 0x01EBEC30, 52 bytes. Each character is read as unsigned for the
 * test and the change.
 */
void func_01EBEC30(char *path)
{
    while (*path) {
        if ((unsigned char)*path >= 'a' && (unsigned char)*path <= 'z')
            *path = (unsigned char)*path - ('a' - 'A');
        path++;
    }
}
