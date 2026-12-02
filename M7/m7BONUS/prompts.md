# prompts.md — M7BONUS Hero Class

## Starting prompt
"okay here is another assignment instructions:" (I pasted the full assignment
and my Python EREBUS game, and asked to convert my game to C++ for this
assignment.)

## How I used the AI
The AI explained how my Python player maps to a C++ Hero class and wrote the
first version of hero.cpp (private data, constructor, const getters,
takeDamage and heal). I compiled and ran it myself and did the tests.

## Pivot points
1. **File not found.** g++ said hero.cpp didn't exist because my terminal was
   in /workspaces/CSC-134. I moved into M7/m7BONUS and it built.
2. **Output check.** I ran ./hero and got Ayla 0/100, Kael 80/80, then Kael
   50/80, which matched the expected results. g++ printed no warnings.
3. **Private-data test.** I added `ayla.hp = -50;` to main and the compiler
   refused it:

       hero.cpp:28:10: error: 'int Hero::hp' is private within this context

   I then deleted the line and recompiled cleanly.
4. **Git.** My first commit had an empty prompts.md, so I filled it in and
   committed again.

## What I did myself
Saved hero.cpp, compiled and ran it, ran the private-data test, and checked
that the HP stays between 0 and maxHp.

## What the AI did
Wrote the Hero class code and explained how it connects to my Python game.

## Webtoy
(Write one sentence about the Two Heroes, One Rule challenges once you finish
them.)