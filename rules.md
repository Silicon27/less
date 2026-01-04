# Fundamental ruleset

The fundamental *mindset* writing code for such an occasion is: ***Providing code in such a fashion that the compiler recognizes the manipulation of which is constant, therefore, qualified to be completely compile time evaluated***.

The fundamental *rule* says the compiler is allowed to:
- **load addresses of literals** (`adrp`, `add`, `lea`, etc)
- **load immediates** (`mov wX, #N`, `move rX, #N`)
- **copy/move registers** (`mov x1, x0`, `mov rsi, rdi`)
- **branch/call functions** (`bl printf`, `call printf`)
- **return** (`ret`)

And that ***all*** computation other than the aforementioned constitutes runtime computation. 

This would mean restricting the binary to a straight-line program, one where only precomputed data exists, bolstering a "non-computational" model.

Funnily enough, the resulting interpreter does not satisfy turing completeness, as it at runtime technically only manipulates memory, no loops, no recursion, no branching. So it is merely the illusion of an interpreter, one that only ever exists in the compiler, and if I may, a full interpreter in the compiler, a *compiler-interpreter*.

