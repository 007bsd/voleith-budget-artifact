static inline bool check_challenge_3(const uint8_t* chall_3, unsigned int start,
                                     unsigned int lambda) {
  const unsigned int lambda_bytes = lambda / 8;

  uint8_t res = (start % 8) ? (chall_3[start / 8] >> (start % 8)) : 0;
  for (unsigned int bytes = (start + 7) / 8; bytes != lambda_bytes; ++bytes) {
    res |= chall_3[bytes];
  }
  return !res;
}
