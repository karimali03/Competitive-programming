/*
Strategy stealing

In a finite perfect-information game, assume the second player has a forced
win. Look for an opening that lets the first player use the same strategy
with the roles exchanged. Prove that the extra move preserves legal replies
and the result. This rules out a second-player forced win. If every play has
a winner, determinacy makes the first player the winner. With draws, a first
player who avoids losing may still draw.

Chomp example
Use rows and columns increasing away from the poisoned corner. A bite removes
its cell and every cell at least as far along both coordinates. Treat having
only the poison left as a loss for the player to move.

On a rectangle with more than one cell, try biting the opposite corner C.
If this wins, the proof is finished. Otherwise the second player has a winning
reply B. B removes C too, so simply opening with B leaves exactly the same
board. The player to move after that board is now the second player and loses.
The 1 x 1 rectangle has no safe opening. The argument proves existence of a
winning move. Finding it may require a separate algorithm.

Recognition
Symmetric rules and a harmless extra move can suggest this proof. Check the
game's full state, including any occupied cells, turn-dependent resources, and
what happens if the supposed reply is already used. An arbitrary move can lose:
in normal Nim with piles {1,2}, removing both stones from the larger pile
hands the opponent a win. Leaving {1,1} is the winning opening.
*/
