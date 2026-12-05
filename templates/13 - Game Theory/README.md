# Game Theory

| Problem pattern | Template | Build and space | Query or result |
| --- | --- | --- | --- |
| Remove from one arbitrary pile | [Nim](Nim.cpp) | No preprocessing, O(1) extra space | O(p) for p piles. `nim(piles, misere)` reports the winner and one winning move as `{0-based pile, new size}` when available. Sizes are unsigned 64-bit integers. |
| Move one token along a directed edge | [Sprague–Grundy](Sprague-Grundy.cpp) | `dag_grundy(adj, g)` takes O(V+E) time and O(V) extra space | O(1) per vertex to read `g[u]`. Vertices and edges use 0-based IDs. An empty graph clears `g` on success. A cyclic graph returns false. |
| Move one of several independent tokens | [Sprague–Grundy](Sprague-Grundy.cpp) | Reuse the Grundy values from the same graph | O(k+d) time and O(1) extra space for `dag_grundy_move(adj, g, tokens, move)`, where k is the token count and d is the selected vertex's outdegree, or zero on a loss. A true return means `move` contains `{0-based token index, destination vertex}`. |
| Remove an amount from a fixed list | [Sprague–Grundy](Sprague-Grundy.cpp) | `subtraction_grundy(n,takes)` takes O((n+1)(k+1)) time and O(n+k+1) space for k allowed amounts | O(1) for any heap size from 0 to n. Takes must be strictly positive. Empty and duplicate move lists are valid. XOR the values for independent heaps. |
| Prove the second player cannot force a win | [Strategy stealing](<Strategy-Stealing Argument.cpp>) | Static proof note | For symmetric finite games, prove the stolen responses remain legal and retain their outcome. See the Chomp example. |

Both code snippets use the [contest preamble](<../01- Notes/main.cpp>). Check `has_move` before reading `move`. For example, `nim({1,2})` reports a win with `{1,1}` as its witness. The terminal misère position `nim({}, true)` reports a win with `has_move == false`.

## Problem-solving patterns

- **Define a position and what counts as a move.** The state needs all information that affects legal options. In normal play, a terminal state has Grundy value zero and loses. For a single small game, reverse-order win/lose DP often suffices. If `u` can move to `v`, compute `v` first.
- **Use Grundy values when play decomposes.** The game must be finite, impartial, and normal-play. Each turn acts on one component and leaves the rest independent. Take the mex of successor values in one component, then XOR component values across the sum. If one move splits a component, XOR the resulting pieces before inserting that move into the mex set. Shared resources, token collisions, and simultaneous moves can invalidate independence.
- **Recover the move by restoring XOR zero.** Choose a component where `g ^ total < g`. Mex guarantees a move to that smaller Grundy value, and changing the component to it clears the total XOR. In Nim the Grundy value is the pile size. For general heap moves, translate the target Grundy value back into a legal move.
- **Handle misère conventions before reusing the proof.** In misère Nim, with at least two piles larger than one, use ordinary Nim. With one large pile, reduce it to leave an odd count of singleton piles. With only singleton piles left, even parity wins, including zero. A different misère rule needs its own recurrence or proof.
- **Search for a subtraction pattern.** With takes `1..k` in normal play, the heap's Grundy value is `n % (k+1)`. To justify a period for a fixed finite move set, compare full consecutive windows of length equal to the maximum take. A repeated window determines all future values by the recurrence.
- **Separate cycles and scores from termination.** For cycles, decide the problem's draw rule before using retrograde analysis. For scores, try DP on the best score difference, with a recurrence such as `max(gain - opponent_value)` for a zero-sum game.

## Verification

The original strategy-stealing `.cpp` contained bare prose and failed GNU C++17 at line 1. It is now a compilable comment. The original opening sketch needed a legal correspondence between the hypothetical reply and the actual first move. Normal Nim `{1,2}` supplies a concrete warning about arbitrary openings. Taking the entire second pile loses, while reducing it to one wins. The corrected Chomp proof is in the note, and all 25 positive rectangles up to 5 by 5 were checked against `chompBrute`.

The [driver](<../../Stress Testing/audit/13-games.cpp>) includes all three source files with the contest preamble. It uses the repository [generator](<../../Stress Testing/lib/game-theory/gen.cpp>) and [brute references](<../../Stress Testing/lib/game-theory/brute.cpp>) for random DAGs, subtraction, normal and misère Nim, and small Chomp rectangles. It also enumerates the product game directly to check independent-token outcomes and checks that each witness is legal and leaves a losing position. Boundary cases cover empty and cyclic graphs, repeated edges and calls, full-width Nim piles, a chain of 200,000 vertices, a complete ordered DAG of 800 vertices, and 200,000 subtraction sizes.

All three files passed standalone GNU C++17 syntax checks with both integer modes. Optimized GNU C++17 in both modes and widened Clang ASan/UBSan each passed 4,000 seeds and 633,903 checks. The sanitizer runner disables leak checking under the workspace's ptrace sandbox.

```sh
bash 'Stress Testing/audit/13-run.sh' --baseline
# Arguments after --baseline are the first seed and number of seeds.
bash 'Stress Testing/audit/13-run.sh' 42 1
```

The strategy-stealing generalization and the modeling notes received static review. Differential coverage is limited to the stated game rules. In particular, only Nim uses a misère solver here, and cyclic games are detected by the DAG helper without classifying their outcomes.
