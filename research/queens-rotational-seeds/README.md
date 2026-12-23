# Three rotational seeds for Gliński queens

These placements have 79, 103 and 121 queens on hexagonal boards of sides 40, 52 and 61. The Lean theorems check the exact admitted board, cardinality and six-axis conditions. The conjecture for every side at least twelve remains open.

Each pair of positive integers a and b gives six points, using the cyclic rotations of the triple (a,b,−a−b) and their negatives. Include the origin. The C++ search covers the positive rook magnitudes exactly once with the triples a, b and a+b. It selects blocks whose bishop magnitudes b−a, 2a+b and a+2b are distinct from those of the previously selected blocks. The Lean check computes all three rook coordinates and all three differences directly on the resulting points.

The block construction is from [AlyciaBHZ's contribution to the topic discussion](https://github.com/lean4human/L4H-20261223-044336-3581-KotesovecGlinskiQueensExistence/issues/2#issuecomment-7992357932). The original conjecture is due to [Vaclav Kotesovec](https://oeis.org/A309746). The established sevenfold construction in [issue #2](https://github.com/lean4human/L4H-20261223-044336-3581-KotesovecGlinskiQueensExistence/issues/2) can use any of these placements as a starting case.

From the repository root, run the bounded search.

```sh
clang++ -std=c++20 -O3 -Wall -Wextra -Werror research/queens-rotational-seeds/find-rotational-blocks.cpp -o /tmp/queens-rotational-seeds
/tmp/queens-rotational-seeds
```

It found the three placements after visiting 71,719, 142,509 and 120,823 nodes, respectively. The search stops after two million visited nodes per side.

With the topic's pinned dependencies available in `lean/environment`, replay the three witnesses from the repository root.

```sh
work=$(mktemp -d)
cp lean/targets/proposition/Target.lean "$work/QueensTarget.lean"
cp research/queens-rotational-seeds/RotationalSeeds.lean "$work/"
(
  cd lean/environment
  lake env sh -c '
    work=$1
    export LEAN_PATH="$work${LEAN_PATH:+:$LEAN_PATH}"
    lean --root="$work" --trust=0 -DwarningAsError=true -o "$work/QueensTarget.olean" "$work/QueensTarget.lean"
    lean --root="$work" --trust=0 -DwarningAsError=true "$work/RotationalSeeds.lean"
  ' sh "$work"
)
```

The check used Lean 4.35.0 and Mathlib commit `56a005855ea17e0b0958f73ec801ae140b0a1679`. All three witness axiom reports contain only `propext`, `Classical.choice` and `Quot.sound`. The verified target digest is `28562af1f54916a55fa1b1ac059c39e571be236681a0e6f42dce51105facf2f7`.

The original additions are published under CC BY 4.0.

## Three additional starting sizes

The extended search found placements of sides 73, 76 and 85 with 145, 151 and 169 queens respectively. The bounds and six projections were checked independently on the explicit cells and then in Lean.

Use the same compiler flags as above with `find-extended-rotational-blocks.cpp`. It tests sides 73, 76, 85, 88, 97 and 100, with up to 300,000 search nodes per side and ordering. The original ordering found side 73 after 226,275 nodes. With the shuffled candidate ordering, seed 1 found side 76 after 164,748 nodes and seed 4 found side 85 after 72,251 nodes. The other tested sides reached the search budget. Shuffling can vary between C++ library implementations, so the explicit Lean witnesses certify these placements independently of the search order.

To replay the additional witnesses, copy `ExtendedRotationalSeeds.lean` into the same temporary work directory used above. Compile `QueensTarget.lean` and `RotationalSeeds.lean` to `.olean` files, then check `ExtendedRotationalSeeds.lean` with the same Lean path and flags. The three additional axiom reports contain only `propext`, `Classical.choice` and `Quot.sound`.
