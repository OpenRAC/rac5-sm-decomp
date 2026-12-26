# Nonmatching C

The code of the USA release is complete in `src/`
([progress](../progress/README.md)). What is kept here are earlier and other attempts:
C that differs from retail, or that was exact in a local trial before its placement was
reviewed. They show which forms were tried and what each one missed. None of them counts
towards progress, and the header of a file describes its state on the day it was written:
a reason to retry that is given there may be settled by now. Read the accepted source and
the [blocker register](../docs/contributing/matching-blockers.md) first.

The two short level controls `func_00000190` and `func_00002CD8` under
`nonmatching/levels/` have exact linked bodies, but they are not accepted matches; see
[`docs/gates/level-c-witness.md`](../docs/gates/level-c-witness.md).

## Adding an attempt

A new attempt is useful when it could replace a source that has a
[`FAKEMATCH` mark](../AGENTS.md#seven-working-rules), or for code that has no accepted
source yet, such as that of another release. Commit the best useful, publishable C/C++
form with the measured difference and a concrete reason to retry. Keeping it only in a
private scratch directory does not preserve it for other contributors. Scratch variants,
synthetic probes, raw reports and forbidden game or SDK material remain private.

Instruction assembly, raw encoded instructions and fixed-register bindings are excluded
from public C attempts; only calls of the
[reviewed EE helpers](../docs/gates/boot-match-scope.md) are allowed. The marked register
variables, barriers and assembly blocks of
[working rule 6](../AGENTS.md#seven-working-rules) belong to accepted sources: a body that
is exact with one goes to `src/` through the usual review, it does not stay here. An
attempt may hold an ordinary steering form with its `FAKEMATCH` comment. Symbol-only
declaration labels for retail ELF names are allowed and emit no instructions.

Name a primary attempt after its reference symbol, or after a measured address when no
symbol exists. Keep distinct alternatives under the same area's `alternatives/` directory,
with the function name and a form suffix; preserve the reference symbol in the definition
or its symbol-only declaration label. Do not overwrite an older useful form silently.
Record the program and range, the compiler profile, the first difference, the shapes that
were tried and what would justify a retry. An exact form that is not accepted states the
missing boundary, scope or qualification review instead.

After three attempts with the same mismatch class, change the hypothesis or stop.
