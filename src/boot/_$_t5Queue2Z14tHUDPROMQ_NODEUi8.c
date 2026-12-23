/* RAC5 role
 * Symbol: _$_t5Queue2Z14tHUDPROMQ_NODEUi8
 * Name: Queue<tHUDPROMQ_NODE, 8>::~Queue
 * Kind: recovered
 * Subsystem: Interface / Message queue
 * Confidence: high
 * Behavior: Destructor of the message queue: the queue itself needs no work,
 *   and bit 0 of the second argument asks to free the object.
 * Evidence: The boot symbol table names this address. The name is that of
 *   the destructor of the class template Queue with the node type
 *   tHUDPROMQ_NODE and the size 8. __builtin_delete is the global operator
 *   delete.
 * Scope: SCUS_976.15, BOOT 0x01E65220, one placement
 */

/* USA boot 0x01E65220, 36 bytes. */
extern void __builtin_delete(void *block);

void _$_t5Queue2Z14tHUDPROMQ_NODEUi8(void *self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}
