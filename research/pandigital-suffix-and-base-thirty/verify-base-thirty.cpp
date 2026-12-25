#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <gmpxx.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using Wide = unsigned __int128;
using Word = std::uint64_t;

static mpz_class big(Wide value) {
  std::array<Word, 2> limbs{static_cast<Word>(value), static_cast<Word>(value >> 64)};
  mpz_class result;
  mpz_import(result.get_mpz_t(), limbs.size(), -1, sizeof(Word), 0, 0, limbs.data());
  return result;
}

static Wide read_wide(const std::string& input) {
  Wide result = 0;
  for (const char digit : input) {
    if (digit < '0' || digit > '9') throw std::runtime_error("invalid decimal");
    result = result * 10 + (digit - '0');
  }
  return result;
}

static std::vector<unsigned> digits(mpz_class number, unsigned base) {
  std::vector<unsigned> result;
  while (number != 0) {
    result.push_back(mpz_fdiv_q_ui(number.get_mpz_t(), number.get_mpz_t(), base));
  }
  return result;
}

static bool pandigital(const mpz_class& product, unsigned base) {
  const auto expansion = digits(product, base);
  std::uint32_t used = 0;
  for (const unsigned digit : expansion) used |= std::uint32_t{1} << digit;
  return expansion.size() == base && used == (std::uint32_t{1} << base) - 1;
}

static bool verify(unsigned base, Wide proposed) {
  if (base < 12 || base > 30) throw std::runtime_error("scan supports bases 12 through 30");
  const auto printed = big(proposed);
  const mpz_class printed_product = printed * (printed + 1);
  if (!pandigital(printed_product, base)) return false;

  mpz_class minimum = base;
  for (unsigned digit = 2; digit < base; ++digit) minimum = minimum * base + digit;
  Wide low = 0;
  Wide high = proposed;
  while (low < high) {
    const Wide mid = low + (high - low) / 2;
    const auto value = big(mid);
    if (value * (value + 1) < minimum) low = mid + 1;
    else high = mid;
  }

  const auto first_digits = digits(minimum, base);
  const auto last_digits = digits(printed_product, base);
  std::uint32_t prefix = 0;
  unsigned prefix_length = 0;
  while (prefix_length < base &&
         first_digits[base - 1 - prefix_length] == last_digits[base - 1 - prefix_length]) {
    prefix |= std::uint32_t{1} << first_digits[base - 1 - prefix_length];
    ++prefix_length;
  }

  // Three-digit groups are eligible only if their digits are all distinct.
  std::array<Word, 5> powers{1};
  for (unsigned i = 1; i < powers.size(); ++i) {
    powers[i] = powers[i-1] * base * base * base;
  }
  const Word cube = powers[1];
  std::vector<std::uint32_t> masks(cube);
  for (Word group = 0; group < cube; ++group) {
    const unsigned a = group % base;
    const unsigned b = group / base % base;
    const unsigned c = group / (base * base);
    if (a != b && a != c && b != c)
      masks[group] = (1u << a) | (1u << b) | (1u << c);
  }

  const Word step = base - 1;
  const Word target_remainder = (Word(base) * step / 2) % step;
  const Word low_power = powers[2];
  const unsigned groups = (base - prefix_length >= 12) ? 4 : 2;
  const bool shares_low = base - prefix_length >= 6;
  Word checked = 0, passed_low = 0, passed_groups = 0;
  for (Word remainder = 0; remainder < step; ++remainder) {
    if (remainder * (remainder + 1) % step != target_remainder) continue;
    const Wide start = low + (remainder + step - low % step) % step;
    Word tail = start % low_power;
    for (Wide m = start; m < proposed; m += step) {
      ++checked;
      // The residue of the product is determined by the residue of m.
      const Word low_product = tail * (tail + 1) % low_power;
      tail += step;
      if (tail >= low_power) tail -= low_power;
      std::uint32_t used = shares_low ? prefix : 0;
      const auto a = masks[low_product % cube];
      const auto b = masks[low_product / cube];
      if (!a || !b || (a & b) || ((a | b) & used)) continue;
      ++passed_low;
      used |= a | b;
      if (groups == 4) {
        const Word longer = m % powers[4];
        const Word leading = (Wide(longer) * (longer + 1) % powers[4]) / low_power;
        const auto c = masks[leading % cube];
        const auto d = masks[leading / cube];
        if (!c || !d || (c & d) || ((c | d) & used)) continue;
      }
      ++passed_groups;
      const auto value = big(m);
      if (pandigital(value * (value + 1), base)) {
        std::cout << "Earlier witness in base " << base << ": " << value << '\n';
        return false;
      }
    }
  }

  std::cout << base << '\t' << big(low) << '\t' << printed << '\t'
            << prefix_length << '\t' << checked << '\t' << passed_low << '\t'
            << passed_groups << std::endl;
  return true;
}

int main(int argc, char** argv) {
  if (argc != 3) throw std::runtime_error("provide base and printed minimum");
  return verify(std::stoul(argv[1]), read_wide(argv[2])) ? EXIT_SUCCESS : EXIT_FAILURE;
}
