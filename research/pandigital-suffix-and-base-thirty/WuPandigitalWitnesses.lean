import Target
import Mathlib.Tactic.IntervalCases

/-- The base-30 product uses each base-30 digit exactly once. -/
theorem wu_base_thirty_witness : allDigits 30 2622801337455785781428 := by
  unfold allDigits
  decide +kernel

theorem wu_exists_base_twenty_four_through_thirty (n : Nat)
    (lo : 24 ≤ n) (hi : n ≤ 30) (permitted : n % 4 ≠ 3) :
    ∃ m, allDigits n m := by
  interval_cases n
  · exact ⟨7468470450367652, by unfold allDigits; decide +kernel⟩
  · exact ⟨59705969514613035, by unfold allDigits; decide +kernel⟩
  · exact ⟨487357094495846175, by unfold allDigits; decide +kernel⟩
  · exact False.elim (permitted rfl)
  · exact ⟨34452261762372201726, by unfold allDigits; decide +kernel⟩
  · exact ⟨297930994005481958694, by unfold allDigits; decide +kernel⟩
  · exact ⟨2622801337455785781428, wu_base_thirty_witness⟩

#print axioms wu_base_thirty_witness
#print axioms wu_exists_base_twenty_four_through_thirty
