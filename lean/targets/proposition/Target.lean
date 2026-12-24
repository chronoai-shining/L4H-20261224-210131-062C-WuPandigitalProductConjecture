import Mathlib.Data.Nat.Digits.Defs

def allDigits (n m : ℕ) : Prop :=
  0 < m ∧ (Nat.digits n (m * (m + 1))).Perm (List.range n)

def wishpool_target_prop : Prop :=
  ∀ n : ℕ, 2 ≤ n → ((¬ ∃ m : ℕ, allDigits n m) ↔ n % 4 = 3)
