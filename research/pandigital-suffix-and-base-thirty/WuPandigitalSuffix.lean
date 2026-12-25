import Mathlib.Data.Nat.ModEq
import Mathlib.Data.Nat.GCD.Basic
import Mathlib.Data.Fintype.EquivFin
import Mathlib.Tactic

namespace WuPandigital

private def suffixQuotientMap (b k : Nat) (positive : 0 < b) :
    Fin (b ^ k) → Fin (b ^ k) :=
  fun x => ⟨(x.val * (b * x.val + 1)) % b ^ k, Nat.mod_lt _ (pow_pos positive k)⟩

private theorem suffixQuotientMap_injective (b k : Nat) (positive : 0 < b) :
    Function.Injective (suffixQuotientMap b k positive) := by
  intro x y eq
  let c := b * (x.val + y.val) + 1
  have coprime : (b ^ k).Coprime c := by
    apply Nat.Coprime.pow_left
    dsimp only [c]
    rw [Nat.coprime_mul_left_add_right]
    exact Nat.coprime_one_right b
  have residue : x.val * (b * x.val + 1) ≡ y.val * (b * y.val + 1) [MOD b ^ k] :=
    congrArg Fin.val eq
  have crossed := residue.add_left (y.val * c)
  have balance : y.val * c + x.val * (b * x.val + 1) =
      x.val * c + y.val * (b * y.val + 1) := by dsimp only [c]; ring
  rw [balance] at crossed
  have afterCancel := Nat.ModEq.add_right_cancel' _ crossed
  have result := Nat.ModEq.cancel_right_of_coprime coprime.gcd_eq_one afterCancel
  exact Fin.ext (by simpa [Nat.ModEq, Nat.mod_eq_of_lt x.isLt, Nat.mod_eq_of_lt y.isLt] using result)

/-- A base-b suffix ending in zero gives a unique root ending in zero,
    modulo the power of the base that specifies the suffix. -/
theorem suffix_ending_in_zero_has_unique_root {b k r : Nat} (positive : 0 < b)
    (range : r < b ^ (k + 1)) (ends : b ∣ r) :
    ∃! m : Nat, m < b ^ (k + 1) ∧ b ∣ m ∧ m * (m + 1) ≡ r [MOD b ^ (k + 1)] := by
  obtain ⟨q, rfl⟩ := ends
  have qRange : q < b ^ k := by
    rw [pow_succ, Nat.mul_comm (b ^ k)] at range
    exact Nat.lt_of_mul_lt_mul_left range
  obtain ⟨x, image⟩ := Finite.surjective_of_injective
    (suffixQuotientMap_injective b k positive) (⟨q, qRange⟩ : Fin (b ^ k))
  have residues : x.val * (b * x.val + 1) ≡ q [MOD b ^ k] := by
    have equal := congrArg Fin.val image
    change (x.val * (b * x.val + 1)) % b ^ k = q at equal
    simpa [Nat.ModEq, Nat.mod_eq_of_lt qRange] using equal
  refine ⟨b * x.val, ⟨?_, ⟨x.val, rfl⟩, ?_⟩, ?_⟩
  · rw [pow_succ, Nat.mul_comm (b ^ k)]
    exact Nat.mul_lt_mul_of_pos_left x.isLt positive
  · rw [pow_succ, Nat.mul_comm (b ^ k), Nat.mul_assoc]
    exact residues.mul_left' b
  · rintro m ⟨size, ⟨y, rfl⟩, residue⟩
    have yRange : y < b ^ k := by
      rw [pow_succ, Nat.mul_comm (b ^ k)] at size
      exact Nat.lt_of_mul_lt_mul_left size
    have factors : y * (b * y + 1) ≡ q [MOD b ^ k] := by
      rw [pow_succ, Nat.mul_comm (b ^ k), Nat.mul_assoc] at residue
      exact Nat.ModEq.mul_left_cancel' positive.ne' residue
    have same := factors.trans residues.symm
    have eq : suffixQuotientMap b k positive ⟨y, yRange⟩ =
        suffixQuotientMap b k positive x := Fin.ext same
    exact congrArg (fun z : Fin (b ^ k) => b * z.val)
      (suffixQuotientMap_injective b k positive eq)

private theorem residue_for_full_digit_sum (b : Nat) (possible : b % 4 ≠ 3) :
    ∃ r : Nat, r * (r + 1) ≡ b * (b - 1) / 2 [MOD b - 1] := by
  by_cases even : b % 2 = 0
  · let q := b / 2
    have bq : b = 2 * q := by dsimp [q]; omega
    have prodEq : b * (b - 1) = (q * (b - 1)) * 2 := by
      calc
        b * (b - 1) = (2 * q) * (b - 1) := by rw [← bq]
        _ = (q * (b - 1)) * 2 := by ring
    refine ⟨0, ?_⟩
    rw [prodEq]
    simpa [Nat.mul_comm q] using
      (Nat.modEq_zero_iff_dvd.mpr (dvd_mul_right (b - 1) q)).symm
  · obtain ⟨h, rfl⟩ : ∃ h, b = 4 * h + 1 := ⟨b / 4, by omega⟩
    have product : (4 * h + 1) * (4 * h + 1 - 1) = ((4 * h + 1) * (2 * h)) * 2 := by
      rw [Nat.add_sub_cancel]
      ring
    have split : (4 * h + 1) * (2 * h) = (2 * h) * (2 * h + 1) + 4 * h * h := by ring
    refine ⟨2 * h, ?_⟩
    rw [product, Nat.mul_div_cancel _ (by decide : 0 < (2 : Nat)), Nat.add_sub_cancel, split]
    simpa only [Nat.add_zero] using (Nat.ModEq.refl (2 * h * (2 * h + 1))).add
      (Nat.modEq_zero_iff_dvd.mpr (dvd_mul_right (4 * h) h)).symm

/-- The digit-sum congruence and any prescribed suffix ending in zero
    are compatible in every base allowed by the parity condition. -/
theorem suffix_compatible_with_digit_sum {b k r : Nat} (base : 2 ≤ b)
    (possible : b % 4 ≠ 3) (range : r < b ^ (k + 1)) (ends : b ∣ r) :
    ∃ m : Nat, 0 < m ∧ b ∣ m ∧ m * (m + 1) ≡ r [MOD b ^ (k + 1)] ∧
      m * (m + 1) ≡ b * (b - 1) / 2 [MOD b - 1] := by
  obtain ⟨root, ⟨_, rootMultiple, rootEq⟩, _⟩ :=
    suffix_ending_in_zero_has_unique_root (by omega) range ends
  obtain ⟨digitSumRoot, digitSumEq⟩ := residue_for_full_digit_sum b possible
  have coprime : (b ^ (k + 1)).Coprime (b - 1) := by
    apply Nat.Coprime.pow_left
    exact (Nat.coprime_self_sub_right (by omega : 1 ≤ b)).2 (Nat.coprime_one_right b)
  let c := Nat.chineseRemainder coprime root digitSumRoot
  let step := b ^ (k + 1) * (b - 1)
  let m := c.val + step
  have stepPos : 0 < step := Nat.mul_pos (pow_pos (by omega) _) (by omega)
  have first : b ^ (k + 1) ∣ step := dvd_mul_right _ _
  have second : b - 1 ∣ step := dvd_mul_left _ _
  have firstEq : m ≡ root [MOD b ^ (k + 1)] := by
    simpa [m] using c.property.1.add (Nat.modEq_zero_iff_dvd.mpr first)
  have secondEq : m ≡ digitSumRoot [MOD b - 1] := by
    simpa [m] using c.property.2.add (Nat.modEq_zero_iff_dvd.mpr second)
  have basePower : b ∣ b ^ (k + 1) := by rw [pow_succ]; exact dvd_mul_left _ _
  have multiple := (firstEq.of_dvd basePower).trans (Nat.modEq_zero_iff_dvd.mpr rootMultiple)
  refine ⟨m, by dsimp [m]; omega, Nat.modEq_zero_iff_dvd.mp multiple, ?_, ?_⟩
  · exact (firstEq.mul (firstEq.add_right 1)).trans rootEq
  · exact (secondEq.mul (secondEq.add_right 1)).trans digitSumEq

#print axioms suffix_ending_in_zero_has_unique_root
#print axioms suffix_compatible_with_digit_sum

end WuPandigital
