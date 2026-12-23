/* RAC5 role
 * Symbol: func_01EB2B48
 * Name: CloseSound
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Turns a sound track off and removes it from the list of open
 *   tracks. When the list becomes empty it unregisters the mixer callback from
 *   the I/O processor link.
 * Evidence: The opener at 0x01EB2920 stores it in the slot at offset 0x1C,
 *   which BinkClose calls. D_01EFC1D0 is the head of the list that the mixer
 *   walks, and RAD_IOPUnregisterSoundCallback receives the shared record
 *   D_01FD4140.
 * Scope: SCUS_976.15, BOOT 0x01EB2B48, one placement
 */

/* USA boot 0x01EB2B48, 132 bytes. */
typedef struct BinkSound BinkSound;

struct BinkSound {
    unsigned char fields00[0x18];
    int (*set_on_off)(BinkSound *sound, int on);
    unsigned char fields1C[0x8C];
    BinkSound *previous;
    BinkSound *next;
    unsigned char fieldsB0[0xCC];
};

typedef struct SoundCallback SoundCallback;

extern BinkSound *D_01EFC1D0;               /* list of the open sounds */
extern SoundCallback D_01FD4140;
extern int RAD_IOPUnregisterSoundCallback(SoundCallback *callback);

void func_01EB2B48(BinkSound *sound)
{
    sound->set_on_off(sound, 0);
    if (D_01EFC1D0 == sound)
        D_01EFC1D0 = sound->next;
    if (sound->previous)
        sound->previous->next = sound->next;
    if (sound->next)
        sound->next->previous = sound->previous;
    if (D_01EFC1D0 == 0)
        RAD_IOPUnregisterSoundCallback(&D_01FD4140);
}
