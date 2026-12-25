import Target

/-- This multiplier and its successor have every base-33 digit in their product. -/
theorem wu_base_thirty_three_witness : allDigits 33 1979886646644898338439280 := by
  unfold allDigits
  decide +kernel

#print axioms wu_base_thirty_three_witness
