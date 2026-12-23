# Nonmatching C

Keep useful C/C++ hypotheses here until the compiler and complete-program byte
gate accept them. Some local boot slices now reproduce their reference bytes
(`docs/compiler/compiler-witnesses.md`), but their placement and acceptance reviews
are not complete. These candidates do not count toward progress.
Before parking a function or switching targets, commit its best useful,
publishable C/C++ attempt here with the measured difference and a concrete
reason to retry. Keeping that attempt only in a private scratch directory does
not preserve it for other contributors. Scratch variants, raw reports and
forbidden game or SDK material remain private.
The accepted boot-only `MEMCARD_Busy__Fv` definition now lives in `src/boot/`.
All other boot witnesses remain provisional here. Instruction assembly, raw encoded
instructions and fixed-register bindings are excluded from public C attempts and
from the compiler witness campaigns; only calls of the
[reviewed EE helpers](../docs/gates/boot-match-scope.md) are allowed. The marked
register variables, barriers and assembly blocks of
[working rule 6](../AGENTS.md#seven-working-rules) belong to accepted sources: a body that is
exact with one goes to `src/` through the usual review, it does not stay here. An
attempt may hold an ordinary steering form with its `FAKEMATCH` comment. Preserve such
experiments privately; leave
their retail intervals in the assembly baseline without C credit. Symbol-only
declaration labels for retail ELF names are allowed and emit no instructions.
The two short level C controls under `nonmatching/levels/` have exact linked
bodies, but they are not accepted matches; see
[`docs/gates/level-c-witness.md`](../docs/gates/level-c-witness.md).

Name a primary attempt after its reference symbol (or a measured address when no
symbol exists). Keep distinct alternatives under the same area's `alternatives/`
directory, with the function name and a form suffix; preserve the reference symbol
in the definition or its symbol-only declaration label. Do not overwrite an older
useful form silently. Record the program/range, compiler profile, first difference,
attempted shapes and what would justify retrying. An exact but unaccepted witness
instead states the missing boundary, scope or qualification review.

After three attempts with the same mismatch class, change the hypothesis or park
the source. Raw reports, synthetic probes and scratch harnesses stay private.
