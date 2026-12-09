/-
  SmallModuliRNS.lean
  Pure Lean 4.14.0 (Init-only, zero sorry, zero external axioms, zero Mathlib).
  Formalizes CRT basis orthogonality and addition homomorphism for moduli {3, 5, 7, 11}.
-/

namespace Holodratic.SmallModuliRNS

def M : Nat := 1155

def crtReconstruct (r3 r5 r7 r11 : Nat) : Nat :=
  (r3 * 385 + r5 * 231 + r7 * 330 + r11 * 210) % M

theorem crt_basis_mod3 : (385 % 3 = 1) ∧ (231 % 3 = 0) ∧ (330 % 3 = 0) ∧ (210 % 3 = 0) := by
  decide

theorem crt_basis_mod5 : (385 % 5 = 0) ∧ (231 % 5 = 1) ∧ (330 % 5 = 0) ∧ (210 % 5 = 0) := by
  decide

theorem crt_basis_mod7 : (385 % 7 = 0) ∧ (231 % 7 = 0) ∧ (330 % 7 = 1) ∧ (210 % 7 = 0) := by
  decide

theorem crt_basis_mod11 : (385 % 11 = 0) ∧ (231 % 11 = 0) ∧ (330 % 11 = 0) ∧ (210 % 11 = 1) := by
  decide

theorem rns_add_mod_hom (a b m : Nat) : ((a % m) + (b % m)) % m = (a + b) % m := by
  rw [Nat.add_mod]

theorem rns_mul_mod_hom (a b m : Nat) : ((a % m) * (b % m)) % m = (a * b) % m := by
  rw [Nat.mul_mod]

end Holodratic.SmallModuliRNS
