/* USA SCUS_976.15, 0x01E9AD00, 88-byte body.
 * Checks the low three signature bytes, the version byte and the recorded
 * alignment mask for snDllLoaded.
 */
struct snDllModule {
    union {
        unsigned int word;
        unsigned char bytes[4];
    } signature;
    unsigned char fields[0x24];
    unsigned int alignment;
};

int func_01E9AD00(struct snDllModule *module)
{
    if ((module->signature.word & 0xffffffu) != 0x524e53u)
        return 1;

    if ((unsigned int)module->signature.bytes[3] - '1' < 2u)
        return ((module->alignment - 1) & (unsigned int)module) ? 4 : 0;

    return 2;
}
