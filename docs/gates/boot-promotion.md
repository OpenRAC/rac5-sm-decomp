# Boot C promotion protocol

`nonmatching/boot/` contains useful authored C trials, including bodies in a
byte-exact combined boot build. A passing combined build **does not** promote
every body: the rest of the boot may come from the retail assembly baseline,
and a linked symbol's compiled extent alone is not a reviewed retail function
boundary. `src/boot/` and the accepted progress count are reserved for reviewed
placements.

Run the [complete boot gate](boot-trial-gate.md) with the pinned lawful input and
private tools. It recompiles every C source, rejects instruction assembly even
after preprocessing (except the [reviewed EE helpers and the marked
sites](boot-match-scope.md)),
verifies each pinned object, and requires the entire boot
ELF to match. A successful private receipt now includes
`promotion_input_sha256`, a fingerprint of the source files, replacement owners,
compiler profile and generated body catalogue. A changed input makes the old
receipt unusable for promotion triage.

Then run:

```sh
python tools/boot_promotion_audit.py --write --check --require-gate
python tools/boot_promotion_audit.py --candidate memcard_get_widescreen
```

The metadata-only result is ignored at `build/boot-promotion-audit/report.json`.
It lists every campaign owner, its linked symbols, byte extent and reasons for
its status:

- `blocked`: no usable catalogued body, a broken source pin/policy, or invalid
  ownership evidence. Fix the cause and rerun the complete gate.
- `needs_review_or_gate`: the full gate is missing/stale, or unverified padding,
  multiple bodies or control flow require closer boundary review.
- `ready_for_semantic_review`: current exact gate, pinned C source that passes the
  source policy, one
  catalogued body starting at its owner, a normal return or a reviewed direct
  terminal jump, and either no trailing
  gap or one verified zero word supplied by the linker's `ALIGN(8)`. The
  generated catalogue checks that this gap is zero in retail and has no direct
  branch, jump or named code-label target. This is a **shortlist**, not accepted
  progress; indirect targets, aliases, behavior and the real retail function
  boundary still need review.
- `accepted_needs_gate` / `accepted`: a source already in the explicit accepted
  set; the former means this checkout lacks a current exact gate receipt.

For each shortlisted body, review its complete retail function boundary,
branches into and out of that range, aliases, linker symbol, callers, prototype,
data sizes and original behavior. A `jr $ra` and an exact compiled span do not
prove these facts. Record the evidence in the PR. If it survives review, move
the one source definition to `src/boot/`, add it to the explicit accepted set and
gate/profile scope, regenerate progress, then rerun the complete private gate at
the **final commit**. Count only the compiled `body_bytes`, never an alignment
word. The entire owner interval must still be rebuilt exactly without assembly
fallback. CI checks public metadata and source
policy, but cannot replace the private gate or semantic review.

When the code after a returning body has no independently named entry, the
owner may declare `reviewed_return_bytes` for the measured body followed by
one zero word. The gate checks the linked extent, an external caller, closed
return flow through the delay slot, and the absence of incoming control or a
label at the zero word. This makes no claim about the code after that word.

For a compiler-generated terminal jump, explicitly name the reviewed target on
the replacement owner. The gate requires the object's final jump relocation
to that symbol, an independently identified target entry, and closed flow
through the compiled body's delay slot. It checks external direct entries into
the body and into any following alignment word. The review still covers the
incoming arguments, restored state and the original return address at the
transfer.

Some bodies leave in another way. The owner names it, the object has to show the
same exit, and the flow from every entry has to close with no other way out:

- `early_jumps`: the targets of direct jumps before the terminal jump or the last
  return, in address order. Each jump reloads `$ra` and gives the whole frame back, or
  the body has no frame and calls nothing.
- `never_returns="loop"`: the body ends in a branch back into itself and holds no
  return.
- `never_returns="longjmp"`: the body ends in the jump of `__builtin_longjmp`
  through a saved buffer. The receiver that `__builtin_setjmp` stores counts as an
  entry. A `terminal_call` may name a body that is proven never to return.

These bodies also need independent evidence for their end: the frame record that the
program registers for its C++ runtime (`sn_reg_frame`), a boot label, or an outside
call at the next address. When a frame record exists, every body has to have exactly
its size. A body without a label can take its entry from a tail call that closes the
frame of another linked body or leaves a body without a frame, from the thread record of `CreateThread`, or from the
completion callback of `sceSifCallRpc`. Case targets come from the retail jump table
in the pool of the body. Anything else stays refused.

Functions without a name are often reached through a pointer only: the operations
of a device, the callbacks of a library, a comparison for `qsort`. For the entry of
such a body the gate also accepts an address that the program itself keeps. Either
an aligned word of `.data` holds it (a function table, a pointer or a frame record),
or code completes it with `addiu` over a register that has the same `lui` result on
every path of its label interval. The entry must be aligned, and the code before it
must end in a return or a direct jump. The recorded words of removed functions
([`config/boot/linker_residue.tsv`](../../config/boot/linker_residue.tsv)) may stand
between that end and the entry, because nothing enters them either. The other conditions stay the same: closed
return flow, no branch into the body, one zero word that nothing enters, and either
an entry behind that word or `reviewed_return_bytes`.

The audit never moves sources, changes accepted counts or publishes private
bytes. Any span without a global-function extent needs a separate boundary
investigation before it can become a review candidate.
