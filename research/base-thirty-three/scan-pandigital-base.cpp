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
  Word used = 0;
  for (const unsigned digit : expansion) used |= Word{1} << digit;
  return expansion.size() == base && used == (Word{1} << base) - 1;
}

static bool search(unsigned base, Wide offset, Wide width) {
  mpz_class minimum = base;
  for (unsigned digit = 2; digit < base; ++digit) minimum = minimum * base + digit;

  mpz_class discriminant = 4 * minimum + 1;
  mpz_class root;
  mpz_sqrt(root.get_mpz_t(), discriminant.get_mpz_t());
  root = (root - 1) / 2;
  if (root * (root + 1) < minimum) ++root;
  const Wide low = read_wide(root.get_str()) + offset;
  const Wide high = low + width;
  Wide candidate = high;
  const mpz_class lower = big(low);
  const mpz_class upper = big(high - 1);
  const mpz_class lower_product = lower * (lower + 1);
  const mpz_class upper_product = upper * (upper + 1);
  const auto first_digits = digits(lower_product, base);
  const auto last_digits = digits(upper_product, base);
  if (first_digits.size() != base || last_digits.size() != base)
    throw std::runtime_error("search window exceeds the range of products with one digit per base symbol");
  Word prefix = 0;
  unsigned prefix_length = 0;
  while (prefix_length < base &&
         first_digits[base - 1 - prefix_length] == last_digits[base - 1 - prefix_length]) {
    prefix |= Word{1} << first_digits[base - 1 - prefix_length];
    ++prefix_length;
  }

  // Three-digit groups are eligible only if their digits are all distinct.
  std::array<Word, 5> powers{1};
  for (unsigned i = 1; i < powers.size(); ++i) {
    powers[i] = powers[i-1] * base * base * base;
  }
  const Word cube = powers[1];
  std::vector<Word> masks(cube);
  for (Word group = 0; group < cube; ++group) {
    const unsigned a = group % base;
    const unsigned b = group / base % base;
    const unsigned c = group / (base * base);
    if (a != b && a != c && b != c)
      masks[group] = (Word{1} << a) | (Word{1} << b) | (Word{1} << c);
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
    for (Wide m = start; m < candidate; m += step) {
      ++checked;
      // The residue of the product is determined by the residue of m.
      const Word low_product = tail * (tail + 1) % low_power;
      tail += step;
      if (tail >= low_power) tail -= low_power;
      Word used = shares_low ? prefix : 0;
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
        candidate = m;
        std::cout << "witness=" << value << std::endl;
        break;
      }
    }
  }

  std::cout << "interval=[" << big(low) << "," << big(high) << ")"
            << " common_prefix=" << prefix_length << " checked=" << checked
            << " passed_low=" << passed_low << " passed_groups=" << passed_groups;
  if (candidate < high) std::cout << " first_in_interval=" << big(candidate);
  else std::cout << " no_witness";
  std::cout << std::endl;
  return candidate < high;
}

int main(int argc, char** argv) {
  if (argc != 4) throw std::runtime_error("provide a base, offset, and nonzero width");
  const unsigned base = std::stoul(argv[1]);
  if (base < 30 || base > 38 || base % 4 == 3) throw std::runtime_error("expected a base from 30 to 38 that is not 3 modulo 4");
  const Wide width = read_wide(argv[3]);
  if (width == 0) throw std::runtime_error("width must be positive");
  return search(base, read_wide(argv[2]), width) ? EXIT_SUCCESS : 2;
}
