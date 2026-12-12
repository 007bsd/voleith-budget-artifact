__always_inline uint32_t extract_kappabit_uint_inline(uint64_t kappa, uint64_t bitpos, const uint64_t* data) {
  const uint64_t kappa_mask = (UINT64_C(1) << kappa) - 1;
  uint64_t limb_pos = bitpos >> 6;
  uint64_t limb_rem = bitpos & UINT64_C(63);
  if (limb_rem + kappa <= 64) {
    return (data[limb_pos] >> limb_rem) & kappa_mask;
  } else {
    return ((data[limb_pos] >> limb_rem) | (data[limb_pos + 1] << (64 - limb_rem))) & kappa_mask;
  }
}
