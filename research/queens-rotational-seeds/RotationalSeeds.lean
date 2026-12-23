import QueensTarget
import Mathlib.Data.List.Nodup

namespace RotationalSeeds

def block (a b : ℤ) : List GlinskiCell :=
  let c := -a-b
  [(a,b,c), (b,c,a), (c,a,b), (-a,-b,-c), (-b,-c,-a), (-c,-a,-b)]

def board (pairs : List (ℤ × ℤ)) : List GlinskiCell :=
  (0,0,0) :: pairs.flatMap (fun p => block p.1 p.2)

instance (n : ℕ) : DecidablePred (glinskiInside n) := fun p => by
  unfold glinskiInside
  infer_instance

private theorem inside_of_all {n : ℕ} {points : List GlinskiCell}
    (good : points.all (fun p => decide (glinskiInside n p)) = true) :
    ∀ p ∈ points, glinskiInside n p := by
  simpa only [List.all_eq_true, decide_eq_true_eq] using good

private theorem maps_separate {points : List GlinskiCell} {f : GlinskiCell → ℤ}
    (unique : (points.map f).Nodup) {p q : GlinskiCell}
    (hp : p ∈ points) (hq : q ∈ points) (distinct : p ≠ q) :
    f p ≠ f q := by
  have inj := (List.nodup_map_iff_inj_on (List.Nodup.of_map f unique)).mp unique
  intro eq
  exact distinct (inj p hp q hq eq)

theorem of_checked {n : ℕ} {points : List GlinskiCell}
    (size : points.length = 2*n-1)
    (inside : points.all (fun p => decide (glinskiInside n p)) = true)
    (x : (points.map (fun p => p.1)).Nodup)
    (y : (points.map (fun p => p.2.1)).Nodup)
    (z : (points.map (fun p => p.2.2)).Nodup)
    (xy : (points.map (fun p => p.1 - p.2.1)).Nodup)
    (yz : (points.map (fun p => p.2.1 - p.2.2)).Nodup)
    (zx : (points.map (fun p => p.2.2 - p.1)).Nodup) :
    glinskiQueens n points.toFinset := by
  refine ⟨(List.toFinset_card_of_nodup (List.Nodup.of_map _ x)).trans size, ?_, ?_⟩
  · intro p hp
    exact inside_of_all inside p (List.mem_toFinset.mp hp)
  · intro p hp q hq distinct
    have hp' := List.mem_toFinset.mp hp
    have hq' := List.mem_toFinset.mp hq
    exact ⟨maps_separate x hp' hq' distinct, maps_separate y hp' hq' distinct,
      maps_separate z hp' hq' distinct, maps_separate xy hp' hq' distinct,
      maps_separate yz hp' hq' distinct, maps_separate zx hp' hq' distinct⟩

def seed40 : List GlinskiCell := board [(1,38), (9,25), (17,19), (15,18), (5,26), (2,28), (3,8), (4,12), (14,21), (6,23), (10,22), (13,24), (7,20)]

theorem side40 : glinskiQueens 40 seed40.toFinset := by
  apply of_checked <;> decide +kernel

def seed52 : List GlinskiCell := board [(1,49), (2,42), (7,39), (16,22), (10,30), (23,25), (9,19), (15,26), (5,29), (11,36), (3,21), (4,13), (18,33), (8,27), (12,20), (6,37), (14,31)]

theorem side52 : glinskiQueens 52 seed52.toFinset := by
  apply of_checked <;> decide +kernel

def seed61 : List GlinskiCell := board [(1,59), (2,52), (7,49), (3,48), (6,34), (12,24), (15,38), (11,21), (17,33), (5,42), (8,14), (18,23), (9,16), (26,29), (10,35), (4,39), (19,27), (20,37), (13,31), (28,30)]

theorem side61 : glinskiQueens 61 seed61.toFinset := by
  apply of_checked <;> decide +kernel

end RotationalSeeds

#print axioms RotationalSeeds.side40
#print axioms RotationalSeeds.side52
#print axioms RotationalSeeds.side61
