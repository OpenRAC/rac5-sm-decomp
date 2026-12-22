# USA boot ps2fio driver lookup

`ps2fio_get_handle` is a linker alias for an internal routine at
`0x01EBB8C0` in the USA boot. The lookup walks the driver list, calls
the current driver's predicate with the incoming first argument and
returns the first driver for which the predicate returns nonzero. It
returns zero when none accepts the argument.

| Interface fact | Evidence | Confidence |
| --- | --- | --- |
| The list head is `ps2fio_drv_list`, and the next driver pointer is at offset `0xCC`. | [The accepted registration routine](../../src/boot/ps2fioRegisterDevice.c) prepends entries through the same list and offset. | Layout for these two fields. |
| The predicate receives the incoming first argument. Its result is tested for zero. | Target body at `0x01EBB8C0` and callers such as [`ps2fioDopen`](../../src/boot/ps2fioDopen.c) and [`ps2fioGetStat`](../../src/boot/ps2fioGetStat.c). | Calling behavior. |
| The original declaration of that first argument is unresolved. | Among the accepted callers, [`ps2fioGetStat`](../../src/boot/ps2fioGetStat.c) declares an integer, while [`ps2fioDopen`](../../src/boot/ps2fioDopen.c) and [`ps2fioVerifyDir`](../../src/boot/ps2fioVerifyDir.c) declare a path pointer. | Existing declarations need reconciliation. |

Keep the ABI facts separate from a proposed shared C declaration. A
32-bit register can carry either an integer or a pointer. Before choosing
the source type, trace the argument from representative callers into the
registered predicates and check how each predicate consumes it. The list
observations provide no evidence for the types of its unused fields.
