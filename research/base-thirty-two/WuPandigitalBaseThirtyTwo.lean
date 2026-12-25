import Target

/-- This multiplier and its successor have every base-32 digit in their product. -/
theorem wu_base_thirty_two_witness : allDigits 32 213928707360643366035558 := by
  unfold allDigits
  decide +kernel

#print axioms wu_base_thirty_two_witness
