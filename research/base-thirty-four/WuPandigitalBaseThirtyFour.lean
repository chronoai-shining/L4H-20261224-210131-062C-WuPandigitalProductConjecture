import WuPandigitalTarget

/-- The product of this natural number and its successor contains each base-34 digit once. -/
theorem wu_base_thirty_four_witness : allDigits 34 18612071513528039306723160 := by
  unfold allDigits
  decide +kernel

#print axioms wu_base_thirty_four_witness
