import RotationalSeeds

namespace RotationalSeeds

def seed73 : List GlinskiCell := board
  [(1,71), (2,64), (7,61), (3,60), (4,42), (5,48), (10,44), (19,43),
   (11,29), (12,24), (31,34), (27,32), (23,33), (15,52), (14,16), (17,21),
   (9,49), (8,47), (6,35), (13,26), (18,51), (20,37), (22,28), (25,45)]

theorem side73 : glinskiQueens 73 seed73.toFinset := by
  apply of_checked <;> decide +kernel

def seed76 : List GlinskiCell := board
  [(29,45), (16,56), (1,70), (9,59), (7,66), (4,58), (21,39), (14,34),
   (10,54), (17,50), (2,44), (25,36), (31,38), (11,42), (6,20), (15,37),
   (5,28), (3,24), (12,51), (13,30), (8,49), (18,47), (19,22), (23,32),
   (35,40)]

theorem side76 : glinskiQueens 76 seed76.toFinset := by
  apply of_checked <;> decide +kernel

def seed85 : List GlinskiCell := board
  [(6,78), (13,69), (15,61), (29,41), (30,44), (24,55), (18,62), (35,46),
   (4,73), (12,60), (27,56), (7,64), (5,52), (2,63), (9,31), (3,45),
   (10,43), (23,28), (11,21), (14,54), (16,22), (1,36), (20,47), (19,39),
   (8,34), (17,49), (25,50), (26,33)]

theorem side85 : glinskiQueens 85 seed85.toFinset := by
  apply of_checked <;> decide +kernel

end RotationalSeeds

#print axioms RotationalSeeds.side73
#print axioms RotationalSeeds.side76
#print axioms RotationalSeeds.side85
