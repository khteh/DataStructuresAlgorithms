#include "pch.h"
#include "DataStructuresAlgorithms.h"
#ifdef __SIZEOF_INT128__
template int128_t Fibonacci(long);
template int128_t Factorial(size_t, int128_t);
template int128_t FibonacciRecursive(long);
template int128_t FactorialRecursive(size_t, int128_t);
template int128_t BinomialCoefficients(size_t, size_t);
template int128_t BinomialCoefficientsMultiplicative(size_t, size_t);
template int128_t MultinomialCoefficients(size_t, vector<size_t> const&, int128_t);
template int128_t ceil_div(int128_t, int128_t);
template int128_t MinBitTrick(int128_t, int128_t);
template int128_t MaxBitTrick(int128_t, int128_t);
template size_t FactorsCount(int128_t, int128_t);
template size_t FactorsCount(uint128_t, uint128_t);
template uint128_t ceil_div(uint128_t, uint128_t);
template uint128_t Fibonacci(long);
template uint128_t Factorial(size_t, uint128_t);
template uint128_t FibonacciRecursive(long);
template uint128_t FactorialRecursive(size_t, uint128_t);
template uint128_t BinomialCoefficients(size_t, size_t);
template uint128_t BinomialCoefficientsMultiplicative(size_t, size_t);
template uint128_t MultinomialCoefficients(size_t, vector<size_t> const&, uint128_t);
#endif
template int64_t ceil_div(int64_t, int64_t);
template uint64_t ceil_div(uint64_t, uint64_t);
template int64_t Fibonacci(long);
template uint64_t Fibonacci(long);
template int64_t Factorial(size_t, int64_t);
template uint64_t Factorial(size_t, uint64_t);
template uint64_t FibonacciRecursive(long);
template uint64_t FactorialRecursive(size_t, uint64_t);
#ifdef _MSC_VER
// The following are duplicates of int64_t on GNUC / GNUG
template size_t ceil_div(size_t, size_t);
template long MinBitTrick(long, long);
template long MaxBitTrick(long, long);
template size_t FactorsCount(long, long);
template size_t FactorsCount(size_t, size_t);
template size_t MaxZeroProductBruteForce(vector<long> const&, size_t);
template size_t MaxZeroProductBruteForce(vector<size_t> const&, size_t);
#endif
template float Ulp(float);
template double Ulp(double);
template long double Ulp(long double);
template float MachineEpsilonApproximation();
template double MachineEpsilonApproximation();
template long double MachineEpsilonApproximation();
template int MinBitTrick(int, int);
template int64_t MinBitTrick(int64_t, int64_t);
template int MaxBitTrick(int, int);
template int64_t MaxBitTrick(int64_t, int64_t);
template size_t FactorsCount(int, int);
template size_t FactorsCount(int64_t, int64_t);
template size_t FactorsCount(uint64_t, uint64_t);
template size_t MaxZeroProductBruteForce(vector<int64_t> const&, size_t);
template size_t MaxZeroProductBruteForce(vector<uint64_t> const&, size_t);
template int64_t BinomialCoefficients(size_t, size_t);
template uint64_t BinomialCoefficients(size_t, size_t);
template int64_t BinomialCoefficientsMultiplicative(size_t, size_t);
template uint64_t BinomialCoefficientsMultiplicative(size_t, size_t);
template int64_t MultinomialCoefficients(size_t, vector<size_t> const&, int64_t);
template multimap<size_t, string, less<size_t>> flip_map(const map<string, size_t>&, less<size_t>);
long** my2DAlloc(long rows, long cols)
{
	size_t header = rows * sizeof(long*);			// Store the row pointers [i]
	size_t data = rows * cols * sizeof(long);		// Store the data
	long** rowptr = (long**)malloc(header + data); // row pointers + data buffers
	long* dataptr = (long*)(rowptr + rows);		// Pointer arithmetic to get the first location of data buffer
	for (int i = 0; i < rows; i++)
		rowptr[i] = dataptr + i * cols;
	return rowptr;
}
long*** my3DAlloc(long rows, long cols, long heights)
{
	size_t header = rows * sizeof(long*) + rows * cols * sizeof(long*); // Store the row pointers [i] and every cell of the 2D-plane is pointer to the Z-buffer [i][j]
	size_t data = rows * cols * heights * sizeof(long);					  // data
	long*** ptrs = (long***)malloc(header + data);						  // row pointers + 2-D plane of pointers to Z-plane data
	long** columns = (long**)(ptrs + rows);							  // Pointer arithmetic to get the first location of 2D plane of Z-plane pointers [i][j]
	long* dataPtr = (long*)(ptrs + rows + rows * cols);				  // Pointer arithmetic to get the first location of data buffer
	for (long i = 0; i < rows; i++)
	{
		ptrs[i] = columns + i * cols;
		for (long j = 0; j < cols; j++)
			ptrs[i][j] = dataPtr + i * cols * heights + j * heights;
	}
	return ptrs;
}
void testPointerReference(int*& ptr)
{
	free(ptr);
	ptr = (int*)malloc(101 * sizeof(int));
	memset(ptr, 0xabababab, 101 * sizeof(int)); // XXX: sizeof(int*) is 8 bytes on x64!!!
}
/*
The trick needs b − a to come out negative when b < a, so that the sign bit can say which one is smaller. Unsigned numbers have no negative values.
When b < a, b − a wraps around to a large positive number instead.

With 8-bit numbers (uint8_t, range 0–255)

Unsigned arithmetic is modulo 256, so b − a means (b − a) mod 256. The trick reads the top bit, bit 7, which is set when the result is 128 or more:

a	b	b − a (true)	b − a (uint8_t)	top bit	trick says	correct?
10	100	90	  			90				0		a is smaller	✓
100	10	−90				166				1		b is smaller	✓
200	10	−190			66				0		a is smaller	✗ (b = 10 is)
10	200	190				190				1		b is smaller	✗ (a = 10 is)

The top bit only tells you whether the wrapped result landed in the upper half (128–255). That matches “b < a” only when the two numbers are less than 128 apart.
When they’re further apart, the wrap moves the result into the other half, and the answer flips. That’s what happened with Min(4000000000u, 1u): the two values are almost the full 32-bit range apart.

Why signed numbers are different:
In a signed type, b − a really is negative when b < a, as long as it doesn’t overflow. The top bit is defined as the sign, so it gives the right answer whenever the true difference fits in the type.
That’s the same “less than half the range apart” condition, and it’s why the signed version also breaks for Min(LONG_MIN, LONG_MAX).
So the trick reads the sign of the difference, and an unsigned difference never has one. You’d need the borrow, meaning whether b − a wrapped.
The CPU has that as a flag, but C++ doesn’t give you access to it, and calculating it in code amounts to comparing b < a, which is what the plain comparison already does.

Floating point tppes:
'>>' isn’t defined for floating-point types.
You can get around that by reading the raw bits. A double does have a sign bit, bit 63, and std::bit_cast<uint64_t> lets you shift it out.
Unlike integers, floating-point subtraction doesn’t wrap around, so the sign of b − a really does say which one is smaller. I tried that version:

double sign = (bit_cast<uint64_t>(delta) >> 63) & 1;

Picking the smaller value works, but the last line breaks:

Call				Result	Expected
MinBits(2.9, 2.1)	2.1		✓
MinBits(1e20, 1)	0		1
MinBits(inf, 5)		NaN		5
MinBits(-inf, 5)	NaN		−inf

Rounding: The trick returns b by computing a − (a − b). With integers that’s exact. With floating point, each operation rounds. 1e20 − 1 rounds back to 1e20, because a double holds only about 16 significant digits.
		  Then 1e20 − 1e20 = 0, so the 1 is lost. It works for 2.9 and 2.1 only because no information is lost in those subtractions.
Infinity: inf − inf is NaN, and 0 × inf is NaN too. So any call involving infinity returns NaN, even when the sign bit was read correctly.
NaN inputs: NaN has a sign bit too, but it doesn’t mean “smaller” or “larger”. So the result depends on whichever bit pattern the NaN happens to have.
−0.0 and +0.0: These compare equal but have different sign bits. The trick may return either, which can matter if your code later divides by the result.

When this function fails:
The difference overflows whenever the two numbers are more than the type’s maximum apart.
That can only happen when they have opposite signs, such as a large negative and a large positive.
Min(-5000000000000000000, 5000000000000000000) fails the same way, returning the positive value, because their difference of 10¹⁹ exceeds LONG_MAX.
It’s the same limit as with unsigned numbers. The sign bit of b − a only gives the right answer when the true difference fits in the type.
For unsigned types, wrap-around is defined; for signed types, overflow is undefined behaviour.
The plain comparison b < a never computes a difference, so it can’t overflow.
*/
template <signed_integral_type T>
constexpr T MinBitTrick(T a, T b)
{
	// Sign-bit trick. Only valid when b - a doesn't overflow (|a|, |b| < max/2)
	T delta = b - a;
	T sign = (delta >> numeric_limits<T>::digits) & 1; // digits = #value bits: 31 for int, 63 for 64-bit long
	// b > a: sign = 0: returns a
	// b < a: sign = 1: returns a - (a - b) = b
	return a - sign * (a - b);
}
template <signed_integral_type T>
constexpr T MaxBitTrick(T a, T b)
{
	// Sign-bit trick. Only valid when b - a doesn't overflow (|a|, |b| < max/2)
	T delta = a - b;
	T sign = (delta >> numeric_limits<T>::digits) & 1; // digits = #value bits: 31 for int, 63 for 64-bit long
	// b > a: sign = 0: returns a
	// b < a: sign = 1: returns a - (a - b) = b
	return a - sign * (a - b);
}
/*
Machine epsilon is usually defined as one fixed number per type: the gap just above 1.0. That’s numeric_limits<double>::epsilon() = 2⁻⁵² ≈ 2.22 × 10⁻¹⁶. It doesn’t change.
ULP (“unit in the last place”) is the gap between a particular value and the next double. It changes with value. This function computes the ULP.
The result equals machine epsilon only when value is in [1, 2).

value				Ulp(value)
0.0 and −0.0		4.94 × 10⁻³²⁴
1.0 and −1.0		2.22 × 10⁻¹⁶
denorm_min(), min()	4.94 × 10⁻³²⁴
max() and lowest()	1.996 × 10²⁹²
inf, NaN			NaN

Two things to know:
At powers of 2, it gives the gap above. Ulp(1.0) is 2⁻⁵² even though the gap below 1.0 is 2⁻⁵³. That’s the definition it uses (the gap above the magnitude), not a bug. If you’d rather get the smaller gap, you’d need a different definition.
-ffast-math breaks it. As we saw with NaN, that flag lets the compiler remove isnan and isinf checks, so infinity and NaN inputs would no longer return NaN. Finite values are unaffected.

Use case: It tells you how precisely a floating-point type can represent numbers near a given value.
*/
template <floating_point_type T>
constexpr T Ulp(T value)
{
	T a = fabs(value);
	if (isnan(a) || isinf(a))
		return numeric_limits<T>::quiet_NaN(); // no meaningful gap
	T up = nextafter(a, numeric_limits<T>::infinity());
	return isinf(up) ? a - nextafter(a, T(0)) // a == max(): use the gap below
		: up - a;
}
/*
There’s no mathematical reason for 4. It’s a rule of thumb, and it is copied from GoogleTest. Here’s its own comment from gtest-internal.h, next to kMaxUlps = 4:
The maximum error of a single floating-point operation is 0.5 units in the last place. On Intel CPU’s, all floating-point calculations are done with 80-bit precision, while double has 64 bits.
Therefore, 4 should be enough for ordinary use.
*/
template <floating_point_type T>
constexpr bool AlmostEqual(T a, T b, size_t ulps)
{
	return fabs(a - b) <= ulps * Ulp(max(fabs(a), fabs(b)));
}
template <floating_point_type T>
constexpr T MachineEpsilonApproximation()
{
	T e = 1.0;
	for (; (1 + 0.5 * e) != 1.0; e *= 0.5);
	return e;
}
generator<const size_t&> GenerateSequence(size_t start, size_t end)
{
	// whatever you like here, e.g.
	co_yield 123;
	co_yield ranges::elements_of(ranges::iota_view{ start, end });
	co_yield 456;
}
generator<const size_t&> Generate2Sequence(size_t start, size_t end, size_t start1, size_t end1)
{
	// whatever you like here, e.g.
	co_yield 123;
	co_yield ranges::elements_of(ranges::iota_view{ start, end });
	co_yield ranges::elements_of(ranges::iota_view{ start1, end1 });
	co_yield 456;
}
/* Assume ASCII character set */
bool isUniqueString(string const& str)
{
	size_t i;
	bool char_set[256];
	for (i = 0; i < 256; i++)
		char_set[i] = false;
	for (i = 0; i < str.length(); i++)
	{
		if (char_set[str[i]])
			return false;
		char_set[str[i]] = true;
	}
	return true;
}
vector<string> findUnique(vector<string> const& a, vector<string> const& b)
{
	vector<string> result;
	vector<string> c(a);
	c.insert(c.end(), b.begin(), b.end());
	ranges::sort(c);
	for (vector<string>::const_iterator it = c.begin(); it != c.end(); it++)
	{
		if (it != (c.end() - 1))
		{
			if (*it != *(it + 1))
				result.push_back(*it);
			else
				for (;it != (c.end() - 1) && *it == *(it + 1); it++);
		}
		else
			result.push_back(*it);
	}
	return result;
}
bool CanShuffleWithoutRepeat(string& str)
{
	map<char, size_t> repeats;
	size_t maxCount = 0;
	for (string::iterator it = str.begin(); it != str.end(); it++)
	{
		repeats[*it]++;
		maxCount = max(maxCount, repeats[*it]);
	}
	return str.size() - maxCount >= maxCount - 1;
}
size_t CountDistinctSlices1(long m, vector<long>& data)
{
	size_t slices = 0;
	set<string> uniqueslices;
	set<long> unique;
	size_t j;
	for (size_t i = 0; i < data.size();)
	{
		unique.clear();
		unique.emplace(data[i]);
		for (j = i + 1; j < data.size() && !unique.count(data[j]); j++)
			unique.emplace(data[j]);
		for (size_t k = (j - i); k > 0; k--)
			slices += k;
		i = j;
	}
	return slices;
}
// a.push_back(3); // 3
// a.push_back(4); // 2
// a.push_back(5); // 1
// a.push_back(5); // 2
// a.push_back(2); // 1
// XXX: I don't know what this function is doing. May remove this function!
size_t CountDistinctSlices(vector<long>& data)
{
	size_t slices = 0, start = 0;
	set<long> unique;
	for (size_t i = 0; i < data.size(); i++)
	{
		if (!unique.count(data[i]))
			unique.emplace(data[i]); // {3, 4, 5}, {5, 2}
		else
		{
			slices += SequenceSum(i - start); // f(3) = 1+2+3 = 6
			start = i;						  // 3
			unique.clear();
			unique.emplace(data[i]); // 5
		}
	}
	return slices + SequenceSum(data.size() - start); // 6 + f(2) = 6 + 3 = 9
}
// "Hello World!!!" -> "!!!dlroW olleH"
void reverse(string& str)
{
	size_t pivot = str.size() / 2 + str.size() % 2;
	for (size_t i = 0, tail = str.size() - 1; i < pivot; i++, tail--)
	{
		swap(str[tail], str[i]);
	}
}
/*
 * "Hello World!!!" -> "World!!! Hello"
 * 1: "Hello World!!!" -> "!!!dlroW olleH"
 * 2: "!!!dlroW olleH" -> "World!!! Hello"
 */
void ReverseWords(string& str)
{
	reverse(str);
	for (size_t i = 0, j = 0; i != string::npos; j = i + 1)
	{
		i = str.find(" ", j);
		if (i != string::npos)
		{
			string tmp = str.substr(j, i - j);
			reverse(tmp);
			str.replace(j, i - j, tmp);
		}
		else
		{
			string tmp = str.substr(j);
			reverse(tmp);
			str.replace(j, str.size() - j, tmp);
		}
	}
}
/* "  Hello World!!!  " -> "World!!! Hello"
 * 1: "Hello World!!!" -> "!!!dlroW olleH"
 * 2: "!!!dlroW olleH" -> World!!! Hello"
 */
void ReverseWordsTrimmed(string& str)
{
	reverse(str);
	for (size_t i = 0, j = 0; i != string::npos && j < str.size();)
	{
		i = str.find(' ', j);
		if (i != string::npos)
		{
			size_t k = i;
			for (; str[k] == ' '; k++)
				;
			if (!i)
			{ // If str is prefixed with spaces
				str = str.substr(k);
				continue;
			}
			else if (k == str.size()) // if str ends with spaces
				str.erase(i, k - i);
			else if ((k - i) > 1) // More than one space in between words
				str.erase(i, k - i - 1);
			string tmp = str.substr(j, i - j);
			reverse(tmp);
			str.replace(j, i - j, tmp);
		}
		else
		{
			string tmp = str.substr(j);
			reverse(tmp);
			str.replace(j, str.size() - j, tmp);
		}
		j = i + 1;
	}
}
/*
 * https://leetcode.com/problems/reverse-integer/
 * 100%
 * numeric_limits<int32_t>::min(): -2147483648 (0x80000000), numeric_limits<int32_t>::max(): 2147483647 (0x7fffffff)
 * 																							  964632435
 */
int32_t ReverseInt32(int32_t x)
{
	bool positive = x >= 0;
	int32_t y = 0;
	size_t count = 0;
	for (int32_t i = numeric_limits<int32_t>::max(); i > 0; i /= 10, count++)
		;
	for (size_t i = 0; x; x /= 10, i++)
	{
		if (i == (count - 1) && ((positive && y > numeric_limits<int32_t>::max() / 10) || (!positive && y < numeric_limits<int32_t>::min() / 10)))
			return 0;
		y *= 10;
		if ((positive && y >= 0) || (!positive && y <= 0))
			y += x % 10;
		if ((positive && y < 0) || (!positive && y > 0))
			return 0;
	}
	return y;
}
/*
 * https://leetcode.com/problems/remove-duplicates-from-sorted-array/
 * 100%
 */
size_t RemoveDuplicates(vector<long>& nums)
{
	// remove consecutive (adjacent) duplicates
	// Ex: {1, 2, 1, 1, 3, 3, 3, 4, 5, 4};
	const auto ret = ranges::unique(nums);
	// v now holds {1 2 1 3 4 5 4 x x x}, where 'x' is indeterminate
	nums.erase(ret.begin(), ret.end());
	return nums.size();
}
bool AreAnagrams(string const& s1, string const& s2)
{
	if (s1.size() == s2.size())
	{
		string str1(s1), str2(s2);
		ranges::sort(str1);
		ranges::sort(str2);
		return str1 == str2;
	}
	else
		return false;
}
size_t FindAnagrams(vector<string> const& s, vector<vector<string>>& result)
{
	map<string, vector<string>> anagrams;
	for (vector<string>::const_iterator it = s.begin(); it != s.end(); it++)
	{
		string s1(*it);
		ranges::sort(s1);
		anagrams[s1].push_back(*it);
	}
	size_t count = 0;
	for (map<string, vector<string>>::const_iterator it = anagrams.begin(); it != anagrams.end(); it++)
	{
		/*
			2 elements: a a = [0,1] 1 pair of anagrams
			3 elements: a a a = [0,1],[1,2],[0,2] 3 pairs of anagrams
			4 elements: a a a a = [0,1],[1,2],[2,3],[0,2],[0,3] 5 pairs of anagrams
			(n+1)*n/2 - n = ((n+1)*n - 2n) / 2 = (n^2 + n - 2n) / 2 = (n^2 - n) / 2 = (n * (n - 1)) / 2 (Note: Multiply BEFORE divide!)
		*/
		if (it->second.size() > 1)
			result.push_back(it->second);
		count += ((it->second.size() - 1) * it->second.size()) / 2;
	}
	return count;
}
/* https://www.hackerrank.com/challenges/sherlock-and-anagrams/problem
 * 100%
 */
size_t SherlockAndAnagrams(string const& s)
{
	vector<string> strings;
	vector<vector<string>> anagrams;
	for (size_t i = 0; i < s.size(); i++)
		for (size_t len = 1; len <= s.size() - i; len++)
			strings.push_back(s.substr(i, len));
	return FindAnagrams(strings, anagrams);
}
// Return occurrance of any anagram of s2 in s1
vector<size_t> FindSubString(string const& s1, string const s2)
{
	vector<size_t> result;
	if (s1.size() >= s2.size())
		for (size_t i = 0; i < s1.size(); i++)
		{
			if (AreAnagrams(s1.substr(i, s2.size()), s2))
				result.push_back(i);
		}
	return result;
}
void copy_on_write_string()
{
	const char* cptr, * cptr1;
	string s1("Hello World!!!");
	string s2 = s1;
	cptr = s1.c_str();
	cptr1 = s1.c_str();
	cout << hex << "s1 @ " << (void*)(cptr) << endl;
	cout << "s2 @ " << (void*)(cptr1) << endl;
	s2 += " Hello World!!!";
	cptr = s1.c_str();
	cptr1 = s1.c_str();
	cout << hex << "s1 @ " << (void*)(cptr) << endl;
	cout << "s2 @ " << (void*)(cptr1) << endl;
}
template <arithmetic_type T>
constexpr T FibonacciRecursive(long n)
{
	// {0 1 1 2 ...}
	return (n <= 1) ? n : Fibonacci<T>(n - 2) + Fibonacci<T>(n - 1);
}
/* Bottom-up Dynamic Programming
 */
template <arithmetic_type T>
constexpr T Fibonacci(long n)
{
	/* 0 1 2 3
	 * {0 1 1 2 3 5 8}
	 * {0, 1}, {1, 1}, {1, 2}, {3, 2}, {3, 5}
	 * [a,b] = [0,1] => a=0, b=1
	 * [a,b] = [1,1] => a=b=1, b=a+b=0+1=1
	 * [a,b] = [1,2] => a=b=1, b=a+b=1+1=2
	 */
	// https://stackoverflow.com/questions/79421066/c-long-double-128-bit-precision
	/*
	vector<T> result = {0, 1};
	if (n <= 1)
		return n;
for (size_t i = 2; i <= (size_t)n; i++)
	result[i % 2] = result[(i - 2) % 2] + result[(i - 1) % 2];
return result[n % 2];
	*/
	T a = 0, b = 1;
	if (!n)
		return 0;
	else if (n > 0)
		for (size_t i = 2; i <= (size_t)n; i++)
		{
			T temp = a + b;
			a = b;
			b = temp;
		}
	else
		for (long i = -2; i >= n; i--)
		{
			T temp = a - b;
			a = b;
			b = temp;
		}
	return b;
}
/* https://www.hackerrank.com/challenges/fibonacci-modified/problem
 * 100%
 * 0 <= t1, t2 <= 2
 * 3 <= n <= 20
 *
 * t1:0, t2: 1, n:4
 * 0 1 2 3 4
 * 0 1 1 2 5
 *
// Index: 0 1 2 3 4 5  6   7	  8
// Value: 0 1 1 2 5 27 734 538783 ...
 */
string FibonacciBigNumber(size_t t1, size_t t2, size_t n)
{
	if (!n)
		return to_string(t1);
	else if (n == 1)
		return to_string(t2);
	BigNumber _t1 = BigFromNumber(t1), _t2 = BigFromNumber(t2);
	for (size_t i = 2; i <= n; i++)
	{
		BigNumber tmp = BigAdd(_t1, BigMultiply(_t2, _t2));
		_t1 = move(_t2);
		_t2 = move(tmp); // After the move, tmp is in a “valid but unspecified” state. For vector, that’s empty in practice. You may only destroy it or assign it a new value,
	}
	return BigToString(_t2);
}
/* https://www.hackerrank.com/challenges/fibonacci-modified/problem
 * 0 <= t1, t2 <= 2
 * 3 <= n <= 20
 *
 * t1:0, t2: 1, n:4
 * 0 1 2 3 4
 * 0 1 1 2 5
 *
// Index: 0 1 2 3 4 5  6   7	  8
// Value: 0 1 1 2 5 27 734 538783 ...
 * XXX
 * This fails 3 tests due to timeout!
 * Timeout for n >= 20. 2 tests timeout.
 */
string FibonacciModified(size_t t1, size_t t2, size_t n)
{
	// Index: 0 1 2 3 4 5  6   7	  8
	// Value: 0 1 1 2 5 27 734 538783 ...
	Arithmetic<char> arithmetic;
	vector<vector<char>> result(2, vector<char>());
	if (!n)
		return to_string(t1);
	else if (n == 1)
		return to_string(t2);
	arithmetic.NumberToVector(t1, result[0]);
	arithmetic.NumberToVector(t2, result[1]);
	for (size_t i = 2; i <= n; i++)
	{
		vector<char> num1(result[(i - 2) % 2]), num2;
		arithmetic.NumberVectorsMultiplication(result[(i - 1) % 2], result[(i - 1) % 2], num2);
		arithmetic.NumberVectorsSum(num1, num2, result[i % 2]);
	}
	return arithmetic.DigitsVectorToNumberString(result[n % 2]);
}
/* https://www.hackerrank.com/challenges/fibonacci-modified/problem
 * XXX: This is slightly better. It fails 2 tests due to timeout!
 */
string FibonacciModifiedStringArithmetic(size_t t1, size_t t2, size_t n)
{
	// Index: 0 1 2 3 4 5  6   7	  8
	// Value: 0 1 1 2 5 27 734 538783 ...
	if (!n)
		return to_string(t1);
	else if (n == 1)
		return to_string(t2);
	StringArithmetic arithmetic;
	vector<string> result = { to_string(t1), to_string(t2) };
	for (size_t i = 2; i <= n; i++)
		result[i % 2] = arithmetic.NumberStringSum(result[(i - 2) % 2], arithmetic.NumberStringMultiplication(result[(i - 1) % 2], result[(i - 1) % 2]));
	return result[n % 2];
}
/* http://web2.0calc.com/
 * 64-bit max is 18446744073709551615
 * Overflow happens at 21!
 */
template <arithmetic_type T>
constexpr T FactorialRecursive(size_t n, T modulo)
{
	if (n <= 0)
		return 1;
	T result = n * Factorial<T>(n - 1);
	return modulo ? result % modulo : result;
}
template <arithmetic_type T>
constexpr T Factorial(size_t n, T modulo)
{
	/* 0 1 2 3 4
	 * {1 1 2 6 24 ...}
	 * result = 1,
	 */
	T result = 1;
	if (n <= 0)
		return 1;
	for (size_t i = 2; i <= (size_t)n; i++)
	{
		T tmp = result * i;
		if ((result > 0 && tmp < 0) || (result < 0 && tmp > 0))
			throw range_error("overflow!");
		result = tmp;
		if (modulo)
			result %= modulo;
	}
	return result;
}
// Integer division rounded up (toward positive infinity), e.g. 7 / 2 == 4, -7 / 2 == -3.
template <typename T>
constexpr T ceil_div(T x, T y)
{
	T q = x / y;
	if (x % y && ((x % y < 0) == (y < 0)))
		++q;
	return q;
}
/*
 * https://en.wikipedia.org/wiki/Binomial_coefficient
 *
 * Optimize for counting number of unordered pairs - order doesn't matter same items with different orders are counted as the same pair:
1 2 3 4 5 6 7 8 9 10
9 8 7 6 5 4 3 2 1 0 = 9*(10/2) = (n-1)*(n/2) = 45
							   = n(n-1) / 2

1 2 3 4 5 6 7 8 9
8 7 6 5 4 3 2 1 0 = 8*4+4 = (n-1)*(n/2) + (n/2)
						  = n(n-1) / 2 + n/2
						  = n/2 * (n-1 + n)
						  = n/2 * (2n - 1)
						  = n/2 * 2n - n/2
						  = n^2 - n/2
						  = n(n - 1) / 2

If unordered pairs of the repeats allowed, #pairs = n(n - 1) / 2 + n
						  = n(n - 1) / 2 + n/2 * 2
						  = [n(n - 1) + 2n] / 2
						  = [n(n - 1 + 2)] / 2
						  = n(n + 1) / 2
						  = C(n, 2)

For unordered pairs, where {a, b} and {b, a} count once, taken from a list of n different items:
1. The two items must differ: n(n − 1)/2. This is "n choose 2", written C(n, 2).
2. The two items may be the same: n(n − 1)/2 + n, which simplifies to n(n + 1)/2, or C(n + 1, 2). The extra n are the pairs of an item with itself.

1. "n choose 2" is C(n, 2), not C(n + 1, 2).

Notation				Means						Formula						n = 4
C(n, 2), "n choose 2"	2 different items			n(n − 1)/2					6
C(n + 1, 2)				2 items, repeats allowed	n(n + 1)/2					10
C(n, 4), "n choose 4"	4 different items			n(n − 1)(n − 2)(n − 3)/24	1
C(n + 3, 4)				4 items, repeats allowed	n(n + 1)(n + 2)(n + 3)/24	35

The "+ 1" and "+ 3" come from the shift trick, which converts "repeats allowed" into "all different". They're not part of "n choose k" itself.
The repeats-allowed version is sometimes called "n multichoose k".

2. C(m, k) has k factors on top, divided by k!

C(m, k) = m × (m − 1) × … × (m − k + 1) / k!

k = 2: two factors over 2! = 2, so C(m, 2) = m(m − 1)/2.
k = 4: four factors over 4! = 24, so C(m, 4) = m(m − 1)(m − 2)(m − 3)/24.

For k = 2 there are only two factors on top, so it looks like "first × last ÷ 2". That pattern doesn't extend. For k = 4 you need all four factors, and the division is by 4! = 24, not 4.
With m = n + 3 the four factors are (n + 3)(n + 2)(n + 1)n, which is why C(n + 3, 4) = n(n + 1)(n + 2)(n + 3)/24.
Check with n = 3: n(n + 3)/4 = 3 × 6 / 4 = 4.5. That can't be right, since a count can't be a fraction. The correct value is 3 × 4 × 5 × 6 / 24 = 15, the 15 multisets listed in my previous answer.

#pairs:
a b c d
3 2 1 0 => 3 + 2 + 1 => (n - 1) + 2 + 1 = (n - 1) + 3 = (n - 1) +
		= n(n+1) / 2 - n
		= (n^2 + n)/2 - n
		= (n^2 + n - 2n) / 2
		= (n^2 - n) / 2
		= n(n - 1) / 2

[a,b] [a,c] [a,d] [b,c] [b,d] [c,d]
[a,a] [b,b] [c,c] [d,d]

a b c d e
4 3 2 1 0 => 4 + 3 + 2 + 1 = 10

a b c d e f
5 4 3 2 1 0 => 5 + 4 + 3 + 2 + 1 = 15
 */
template <arithmetic_type T>
constexpr T BinomialCoefficients(size_t n, size_t k)
{
	if (n == k)
		return 1;
	else if (n < k)
		return 0;
	else if (k == 2) // unordered pairs
		return n * (n - 1) / 2;
	return Factorial<T>(n) / (Factorial<T>(k) * Factorial<T>(n - k));
}
/*
https://en.wikipedia.org/wiki/Binomial_coefficient#Multiplicative_formula
https://stackoverflow.com/questions/15301885/best-way-of-calculating-n-choose-k
*/
template <arithmetic_type T>
constexpr T BinomialCoefficientsMultiplicative(size_t n, size_t k)
{
	if (n == k)
		return 1;
	else if (n < k)
		return 0;
	else if (k == 2) // unordered pairs
		return n * (n - 1) / 2;
	T result = 1;
	for (size_t i = 1; i <= k; i++)
		result = result * (n - i + 1) / i; // XXX: Using result *= syntax will yield smaller results. Use result = result * (n - i + 1) / i instead to multiply all the factors first before division.
	return result;
}
/*
 * https://en.wikipedia.org/wiki/Multinomial_theorem
 * Permutations of length-nword with n1 a's, n2 b's, ..., nk z's = n! / (n1! * n2! * ... * nk!)
 */
template <arithmetic_type T>
T MultinomialCoefficients(size_t n, vector<size_t> const& k, T modulo)
{
	T divisor = 1;
	for (vector<size_t>::const_iterator it = k.begin(); it != k.end(); it++)
		divisor *= Factorial<T>(*it, modulo);
	T result = Factorial<T>(n) / divisor;
	return modulo ? result % modulo : result;
}
constexpr long SequenceSum(long n)
{
	// return (n <= 0) ? 0 : n + SequenceSum(n - 1);
	return (n + 1) * (n) / 2;
}
/*
 https://leetcode.com/problems/factorial-trailing-zeroes/description/
 100%
 Trailing zeros are contributed by pairs of 5 and 2, because 5*2 = 10.
 To count the number of pairs, we just have to count the number of multiples of 5. Since factorial counts down, as long as there is a '5', there is a '2'.
 Note that while 5 contributes to one multiple of 10, 25 contributes two (because 25 = 5*5).
 Examples:
 25(5*5) 24 23 22 21 20(5*4) 19 18 17 16 15(5*3) 14 13 12 11 10(5*2) 9 8 7 6 5 4 3 2 1 => 6 zeroes
 10(5*2) 9 8 7 6 5 4 3 2 1 => 2 zeroes
 25! #fives: [25,20,15,10,5] 25/5 = 5, 5/5 = 1 => 5+1=6
 30! #fives: [30,25,20,15,10,5] 30/5 = 6, 6/5 = 1 => 6+1=7
 35! #fives: [35,30,25,20,15,10,5] 35/5 = 7, 7/5 = 1 => 7+1=8
 40! #fives: [40,35,30,25,20,15,10,5] 40/5 = 8, 8/5 = 1 => 8+1=9
 45! #fives: [45,40,35,30,25,20,15,10,5] 45/5 = 9, 9/5 = 1 => 9+1=10
 50! #fives: [50,45,40,35,30,25,20,15,10,5] 50/5 = 10, 10/5 = 2 => 10+2=12 <- 50 = 5 * 5 * 2
  */
size_t FactorialTrailingZeroesCount(size_t n)
{
	size_t count = 0;
	for (size_t i = 5; n / i; i *= 5)
		count += (n / i);
	return count;
}
/*
 * A negative factor gives the same count as its positive version, so it adds nothing. The values that actually cause problems are 0 and 1.
 * Why a negative factor is redundant
 * Divisibility ignores the sign: if 2 divides a number, so does −2. Counting with −2 gives the same answer as counting with 2:
 * FactorsCount(8, -2):  8 → -4 → 2 → -1     3 divisions, same as FactorsCount(8, 2)
 * What you’re counting is how many times the factor divides the number, so the sign of the factor never changes the result. The sign of the number doesn’t matter either; that’s why negative inputs work.
 */
template <integral_type T>
constexpr size_t FactorsCount(T number, T factor)
{
	size_t count = 0;
	assert(factor >= 2); // 0: division by zero, 1: infinite loop
	if (number)			 // 0 is divisible by any factor forever
		for (; !(number % factor); count++, number /= factor)
			;
	return count;
}
/* Codility MaxZeroProduct (task page no longer available on codility.com)
 * Given an array of N positive integers, returns the maximum number of trailing zeros of the number obtained by multiplying three different elements from the array.
 * Numbers are considered different if they are at different positions in the array.
 * 100% correctness However, performance is bad with O(N**3).
 * DynamicProgramming::MaxZeroProduct
 */
template <integral_type T>
size_t MaxZeroProductBruteForce(vector<T> const& data, size_t elementCount)
{
	size_t result = 0;
	map<T, zerofactors_t> multipleMap;
	typename map<T, zerofactors_t>::const_iterator it;
	vector<zerofactors_t> factors;
	for (size_t i = 0; i < data.size(); i++)
		if (!(data[i] % 10 && data[i] % 2 && data[i] % 5))
		{
			it = multipleMap.find(data[i]);
			zerofactors_t factor;
			if (it == multipleMap.end())
			{
				factor.two = FactorsCount<long>(data[i], 2);
				factor.five = FactorsCount<long>(data[i], 5);
				multipleMap.emplace(data[i], factor);
				factors.push_back(factor);
			}
			else
			{
				factor.two = it->second.two;
				factor.five = it->second.five;
				factors.push_back(factor);
			}
		}
	if (factors.size() < elementCount)
		result = min(ranges::fold_left(factors | views::transform(&zerofactors_t::two), 0L, plus<size_t>()), ranges::fold_left(factors | views::transform(&zerofactors_t::five), 0L, plus<size_t>()));
	else if (factors.size() > (elementCount - 1))
		for (size_t i = 0; i < factors.size() - (elementCount - 1); i++)
			for (size_t j = i + 1; j < factors.size() - 1; j++)
				for (size_t k = j + 1; k < factors.size(); k++)
				{
					size_t twofactor = factors[i].two + factors[j].two + factors[k].two;
					size_t fivefactor = factors[i].five + factors[j].five + factors[k].five;
					if (min<size_t>(twofactor, fivefactor) > result)
						result = min<size_t>(twofactor, fivefactor);
				}
	return result;
}
long ConsecutiveMaximumSumOfFactors(vector<zerofactors_t>& data, vector<zerofactors_t>& result, int value)
{
	long max_ending_here = 0, max_so_far = 0, count = 0;
	vector<zerofactors_t>::iterator start = data.end(), end = data.end();
	for (vector<zerofactors_t>::iterator it = data.begin(); it != data.end(); it++)
	{
		max_ending_here += (value == 2) ? it->two : it->five;
		if (max_ending_here < 0)
		{
			max_ending_here = 0;
			start = end = data.end();
		}
		if (max_so_far < max_ending_here)
		{
			max_so_far = max_ending_here;
			if (start == data.end())
				start = it;
			end = it;
		}
		if (++count >= 3)
		{
			max_ending_here = 0;
			count = 0;
		}
	}
	if (start != data.end() && end != data.end())
		result.assign(start, end + 1);
	return max_so_far;
}
bool JSONValidation(string json)
{
	size_t keyCount = 0, valueCount = 0, leftBraceCount = 0, rightBraceCount = 0;
	ostringstream oss;
	string key = "", value = "";
	for (string::const_iterator it = json.begin(); it != json.end(); it++)
	{
		if (*it == '{')
		{
			leftBraceCount++;
			key = "";
			value = "";
			oss.str("");
		}
		else if (*it == '}' || *it == ' ' || *it == ',')
		{
			value = oss.str();
			oss.str("");
			if (value != "")
				valueCount++;
			if (*it == '}')
				rightBraceCount++;
			if (leftBraceCount > rightBraceCount && keyCount > valueCount)
				valueCount++;
		}
		else if (*it == ':')
		{
			key = oss.str();
			oss.str("");
			if (key != "")
				keyCount++;
		}
		else
			oss << *it;
	}
	return leftBraceCount == rightBraceCount && keyCount == valueCount;
}
// 0 1 2 3 4 5 6 7 8 9 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
void FindDistinct(vector<long>& input, vector<long>& output)
{
	for (vector<long>::const_iterator it = input.begin(); it != input.end(); it++)
	{
		vector<long>::const_iterator it1 = it + 1;
		for (; it1 != input.end() && (*it ^ *it1); it1++)
			;
		if (it1 == input.end())
			output.push_back(*it);
	}
}
// http://en.wikipedia.org/wiki/Prime_number - Trial division implementation
void FindPrimes(size_t n, vector<size_t>& result)
{
	if (n <= 3)
		result = { 2, 3 };
	else
	{
		long double j;
		result = { 2, 3 };
		for (size_t i = 4; i <= n; i++)
		{
			long double sqrtI = sqrt(i);
			for (j = 2; j <= sqrtI && (i % (size_t)j); j++)
				;
			if (j > sqrtI)
				result.push_back(i);
		}
	}
}
// https://en.wikipedia.org/wiki/Primality_test
bool IsPrime(size_t n)
{
	if (n <= 3)
		return n > 1;
	else if (!(n % 2) || !(n % 3))
		return false;
	for (size_t i = 5; (i * i) <= n; i += 6) // 5 7 11
		if (!(n % i) || !(n % (i + 2)))
			return false;
	return true;
}
/* https://app.codility.com/programmers/lessons/12-euclidean_algorithm/common_prime_divisors/
 * Correctness: 100%
 * WIP 61% due to timeout
 * A prime is a positive integer X that has exactly two distinct divisors: 1 and X. The first few prime integers are 2, 3, 5, 7, 11 and 13.
A prime D is called a prime divisor of a positive integer P if there exists a positive integer K such that D * K = P. For example, 2 and 5 are prime divisors of 20.
You are given two positive integers A and B. The goal is to check whether the sets of prime divisors of integers A and B are exactly the same.
For example, given:

A = 15 and B = 75, the prime divisors are the same: {3, 5};
A = 10 and B = 30, the prime divisors aren't the same: {2, 5} is not equal to {2, 3, 5};
A = 9 and B = 5, the prime divisors aren't the same: {3} is not equal to {5}.

Given two non-empty arrays A and B of N integers, returns the number of positions K for which the prime divisors of A[K] and B[K] are exactly the same.

For example, given:
	A[0] = 15   B[0] = 75
	A[1] = 10   B[1] = 30
	A[2] = 3    B[2] = 5
the function should return 1, because only one pair (15, 75) has the same set of prime divisors.
N: [1..100,000];
A[i], B[i]: [1..2,147,483,647].
 */
size_t CommonPrimeDivisors(vector<size_t>& data1, vector<size_t>& data2)
{
	vector<size_t> indices;
	if (data1.size() != data2.size())
		throw invalid_argument("Both data1 and data2 must have the same size!");
	if (data1.empty() || data2.empty())
		return 0;
	if (data1.size() == 1 && data2.size() == 1 && data1[0] == 1 && data2[0] == 1)
		return 1;
	size_t maxNum = max<size_t>(*ranges::max_element(data1), *ranges::max_element(data2));
	vector<size_t> primes;
	FindPrimes(maxNum, primes);
	for (size_t i = 0; i < data1.size(); i++)
	{
		maxNum = max(data1[i], data2[i]);
		bool flag = true;
		for (vector<size_t>::const_iterator it = primes.begin(); flag && it < primes.end() && *it <= maxNum; it++)
			flag = !(!(data1[i] % *it) ^ !(data2[i] % *it));// FALSE if *it can only divide one of data1 or data2
		if (flag)
			indices.push_back(i);
	}
	return indices.size();
}
string uncompress(string const& str)
{
	ostringstream oss;
	for (size_t i = 0; i < str.size();)
	{
		if (isalpha(str[i]))
			oss << str[i++];
		else if (isdigit(str[i]))
		{
			char* end(nullptr);
			errno = 0;
			unsigned long repeat = strtoul(&str[i], &end, 10);
			if (!errno && repeat > 0 && repeat < numeric_limits<unsigned long>::max())
			{
				if (*end)
					for (; str[i] != end[0]; i++);
				else
					i++;
				ostringstream oss1;
				for (size_t k = 0; k < repeat; oss1 << oss.str(), k++);
				oss.str("");
				oss << oss1.str();
			}
			else
				i++;
		}
	}
	return oss.str();
}
/*
 "0010110100" => Length: 4
 "0010110110" => Length: 5
 */
size_t FindLongestContiguousPattern(string& str, char c)
{
	size_t max = 0;
	int index = -1;
	size_t count = 0;
	for (size_t i = 0; i < str.size(); i++)
		if (str[i] == c)
			count++;
		else if (max < count)
		{
			max = count;
			if (i > 0 && str[i - 1] == c && str[i + 1] == c)
			{
				/*
				11011 -> i:2, count:2, index: 3, max:2
				11011101 -> i:6, count: 6-3=3, index: 6
				*/
				count = (index != -1) ? i - index : count + 1;
				index = i;
			}
		}
		else
			count = 0;
	if (index > 0)
		str[index] = c;
	return max;
}
/*
 * https://leetcode.com/problems/longest-consecutive-sequence/
 * 100%
 */
size_t LongestConsecutive(vector<size_t>& nums)
{
	if (nums.empty())
		return 0;
	ranges::sort(nums);
	size_t longest = 0, cnt = 1;
	for (size_t i = 1; i < nums.size(); i++)
	{
		if (nums[i] == nums[i - 1] + 1)
			cnt++;
		else if (nums[i] != nums[i - 1])
		{
			if (cnt > longest)
				longest = cnt;
			cnt = 1;
		}
	}
	return max(cnt, longest);
}
/*
 * https://leetcode.com/problems/integer-break/description/
 * 100%
 * f = x * (N-x)
N: Any single factor in the product,

max product: x = N/2 -> N/2 * N/2 (even n); (N-1)/2 * (N+1)/2 (odd n)

Test whether that factor should be split further:

N^2 / 4 >= N
N^2 >= 4N
N >= 4

(N-1)/2 *(N+1)/2 >= N
(N-1)(N+1) >= 4N
N^2 -1 >= 4N
N^2 / 4N >= 1
N/4 >= 1
N >= 5

n:5 result: 2+3=5; 2*3=6
n3: 5/3 = 1, remainder=2
3^1 * 2 = 6

n:7 result: 3+3+1=7; 3*3=9, 2+2+3=7; 2*2*3=12
n3: 7/3=2, remainder=1 -> n3:1, remainder=4
3^1 * 4 = 12

n:8 result: 3+3+2=8; 3*3*2=18, 2+2+2+2 2*2*2*2=16
n3: 8/3=2, reaminder=2
3^2 * 2 = 9*2 = 18

n:10 result: 3+3+3+1=10; 3*3*3=27, 3+3+4=10, 3*3*4=36
n3: 10/3 = 3, remainder=1 -> n3:2, reaminder=4
3^2 * 4 = 9*4 = 36
 */
size_t LargestNumberCompositionProduct(size_t n)
{
	if (n <= 3)
		return n - 1;
	size_t n3 = n / 3, remainder = n % 3;
	if (remainder == 1)
	{
		n3--;
		remainder = 4;
	}
	return pow(3, n3) * (remainder ? remainder : 1);
}
/*
 * dest:  {1,3,5,7,9,11,13,15}
 * source:{6,8,10,12,14}
 * dest:  {1,3,5,[6],7,8,9,10,11 ,12 ,13 ,14 ,15 }
 *
 * dest:  {6,8,10,12,14,16,18}
 * source:{1,3,5,7,9,11}
 * dest:  {1,3,5,[6],7,8,9,10 ,11 ,12 ,14 ,16 ,18 }
 */
void Merge(vector<long>& dest, vector<long>& source)
{
	int k = dest.size() + source.size() - 1;
	int i = dest.size() - 1;
	int j = source.size() - 1;
	dest.resize(k + 1);
	while (i >= 0 && j >= 0)
		dest[k--] = dest[i] > source[j] ? dest[i--] : source[j--];
	while (j >= 0)
		dest[k--] = source[j--];
}
/* http://www.cplusplus.com/reference/cstdlib/rand/
 * A typical way to generate trivial pseudo-random numbers in a determined range using rand is to use
 * the modulo of the returned value by the range span and add the initial value of the range:
 * v1 = rand() % 100;         // v1 in the range 0 to 99
 * v2 = rand() % 100 + 1;     // v2 in the range 1 to 100
 * v3 = rand() % 30 + 1985;   // v3 in the range 1985 to 2014
 */
void shuffleCards(vector<long>& cards)
{
	uint64_t mask = 0; // bitmask of 52 cards.
	int index;
	// Seed with a real random value, if available
	pcg_extras::seed_seq_from<random_device> seed_source;
	// Make a random number engine
	pcg64 rng(seed_source);
	if (!cards.empty() && cards.size() <= 52)
	{
		for (size_t i = 0; i < 52; i++)
		{
			/* index = (rand() % (52 - i)) + i;
			 * i: n  random from n to 51
			 * i: 0  (rand() % 52) + 0  = 0  to 51
			 * i: 1  (rand() % 51) + 1  = 1  to 51
			 * i: 2  (rand() % 50) + 2  = 2  to 51
			 * i: 10 (rand() % 42) + 10 = 10 to 51
			 * i: 26 (rand() % 26) + 26 = 26 to 51
			 * i: 50 (rand() % 2) + 50  = 50 to 51
			 * i: 51 (rand() % 1) + 51  = 51 (Last card left)
			 */
			uniform_int_distribution<int> dist(i, 51);
			index = dist(rng);
			assert(!(mask & ((uint64_t)1 << cards[index])));
			mask |= ((uint64_t)1 << cards[index]);
			swap(cards[i], cards[index]); // Was through an int tmp, which would truncate long values outside int's range
		}
	}
}
void randomSubset(vector<long>& source, size_t count, vector<long>& result)
{
	set<long> masks;
	long index;
	if (count > source.size())
		return;
	//  Seed with a real random value, if available
	pcg_extras::seed_seq_from<random_device> seed_source;
	// Make a random number engine
	pcg64 rng(seed_source);
	for (size_t i = 0; i < count; i++)
	{
		// index = (rand() % (source.size() - i)) + i;
		uniform_int_distribution<long> dist(i, source.size() - 1);
		index = dist(rng);
		// cout << "source[" << index << "]: " << source[index] << endl;
		assert(!masks.count(source[index]));
		masks.emplace(source[index]);
		result.push_back(source[index]);
		swap(source[i], source[index]);
	}
}
/*
 *  0  1  2  3  4  5  6  7  8  9
 * 10 11 12 13 14 15 16 17 18 19
 * 20 21 22 23 24 25 26 27 28 29
 * 30 31 32 33 34 35 36 37 38 39
 * ...
 * 100 101 102 103 104 105 106 107 108 109
 * 110 111 112 113 114 115 116 117 118 119
 *
 * The last digit will repeat every 10 numbers, the last two digits will repeat every 10^2 numbers, the last 3 digits will repeat every 10^3 numbers, etc.
 *
 * So, if there are X 3s between 0 and 9, then we know there are 2x '3' between 0 and 19.
 * Between 0 and 39, we have 4x '3' from the last digit, and another 10 '3's from the first digit.
 *
 * sequence of last m digits (power-1) repeats n/power times.
 *
 * n: 235 digit: 3
 *
 * f(9):
 * power=1
 * repeats (last digit): 1 {3}
 *
 * f(99):	The last digit will repeat every 10 numbers
 * power=10
 * repeats (last digit): 99/10=9: 13,23,33,43,53,63,73,83,93 (within the power of 10)
 * MSBs: 10
 *
 * f(235):  The last two digits will repeat every 10^2 numbers
 * power:100
 * repeats (last 2 digits): 235/100=2 Example: 134, 234
 *
 * repeats = n / power
 * Total(n=235, digit=3) = n/power * f(power-1) + f(n % power) + MSBs
 *
 * MSBs: n / power > digit ? power : (n % power) == digit ? (n % power) + 1 : 0
 *
 * Example:
 * digit:3, n: 35
 * {3,13,23},{30,31,32,3{3},34,35}
 * first digit repeats n/10= 3 times => 3 * f(power - 1) : {3,13,23}
 * + MSBs = 6 {30,31,32,33,34,35}
 * + f(5) {3'3'}
 *
 * So, if there are X 2s between 0 and 99, then we know there are 2x twos between 0 and 199.
 * Between 0 and 299, we have 3x twos from the last two digits, and another 100 2s from the first digit.
 */
size_t CountDigits(char digit, size_t n)
{
	unsigned long power = 1, MSBs = 0;
	if (digit < 0 || digit > 9)
		throw invalid_argument("digit must be between 0 and 9!");
	if (!n)
		return 0;
	for (; (power * 10) < n; power *= 10)
		;
	/* Count MSB digits in the number
	 * 123: power = 100. '1' appears in 100-123
	 * 223: power = 100. '1' appears in 100-199
	 */
	if ((char)(n / power) > digit)
		MSBs = power;
	else if ((n / power) == digit)
		MSBs = (n % power) + 1;

	// Count digit from all other digits
	return (n / power) * CountDigits(digit, power - 1) + CountDigits(digit, n % power) + MSBs;
}
/* https://leetcode.com/problems/count-numbers-with-unique-digits/
 * 100%
 * Given a non-negative integer n, count all numbers with unique digits, x, where 0 ≤ x < 10^n. 0 <= n <= 8
 *
 * MSB: 1-9 count:9 (MSB cannot have '0' digit)
 * next: 0-9 exclude MSB count:9
 * next: 0-9 count:10 - 2 = 8
 * count: 9,9,8,7,6,5,4,3,2,1,0
 *
 * i:		 0 1 2 3 4 5 6 7 8 9 10
 * lastCount: 9 9 8 7 6 5 4 3 2 1 0(-1)
 *
 * n: 1 [0,10) 0-9
 * 10
 *
 * n: 2 [0,100) 0-99
 * Start from LSB:
 * LSB: 10 numbers
 * next: 10 - LSB's digit - '0' = 8 => 80 numbers
 *
 * Start from MSB:
 * MSB: 10 - '0' = 9
 * next: 10 - MSB's digit = 9 => 81 numbers
 *
 * n: 3 [0,1000) 0-999
 * Start from LSB:
 * LSB: 10 numbers
 * next: 10 - LSB's digit = 9
 * next: 10 - 1 ('0') - 2 = 7 => 7 * 9 * 10 = 630
 *
 * Start from MSB:
 * MSB: 10 - '0' = 9 digits
 * next: 10 - MSB's digit = 9
 * next: 8 => 8 * 9 * 9 = 648
 *
 * Starting from MSB will give more unique numbers
 */
size_t CountNumbersWithUniqueDigits(size_t n)
{
	size_t count = 1;
	if (n >= 0 && n <= 1)
		return pow(10, n);
	else if (n <= 10)
	{
		long lastCount = 9;
		for (size_t i = 0; i < n; i++)
		{
			count *= lastCount;
			if (i >= 1)
				lastCount--;
		}
		return count + CountNumbersWithUniqueDigits(n - 1);
	}
	return 0;
}
uint64_t _atoull(string str, char base)
{
	size_t i = 0;
	uint64_t result = 0;
	if ((str.length() > 2) && str[0] == '0' && str[1] == 'x')
	{
		base = 16;
		i = 2;
	}
	for (; i < str.length(); i++)
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			if ((str[i] - '0') >= base)
				break;
			result *= base;
			result += str[i] - '0';
		}
		else if (base == 16 && ((str[i] >= 'a' && str[i] <= 'f') || str[i] >= 'A' && str[i] <= 'F'))
		{
			result *= base;
			if (str[i] >= 'a' && str[i] <= 'f')
				result += str[i] - 'a';
			else
				result += str[i] - 'A';
			result += 10;
		}
		else
			break;
	}
	return result;
}
double _atod(string str, char base)
{
	size_t i = 0;
	bool isRemainder = false;
	double quotient = 0;
	double remainder = 0;
	uint64_t qCount = 1;
	if ((str.length() > 2) && str[0] == '0' && str[1] == 'x')
	{
		base = 16;
		i = 2;
	}
	for (; i < str.length(); i++)
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			if ((str[i] - '0') >= base)
				break;
			if (isRemainder)
			{
				qCount *= base;
				remainder *= base;
				remainder += (double)str[i] - '0';
			}
			else
			{
				quotient *= base;
				quotient += (double)str[i] - '0';
			}
		}
		else if (base == 16 && ((str[i] >= 'a' && str[i] <= 'f') || str[i] >= 'A' && str[i] <= 'F'))
		{
			if (isRemainder)
			{
				qCount *= base;
				remainder *= base;
				if (str[i] >= 'a' && str[i] <= 'f')
					remainder += (double)str[i] - 'a';
				else
					remainder += (double)str[i] - 'A';
				remainder += 10;
			}
			else
			{
				quotient *= base;
				if (str[i] >= 'a' && str[i] <= 'f')
					quotient += (double)str[i] - 'a';
				else
					quotient += (double)str[i] - 'A';
				quotient += 10;
			}
		}
		else if (str[i] == '.')
			isRemainder = true;
		else
			break;
	}
	if (remainder)
	{
		remainder /= qCount;
		return quotient + remainder;
	}
	else
		return quotient;
}
/*
 * https://leetcode.com/problems/string-to-integer-atoi/
 * 100%
 */
long _atoi(string str)
{
	int result = 0;
	bool isNegative = false, isPositive = false, foundNumber = false;
	for (size_t i = 0; i < str.size(); i++)
	{
		if (str[i] == '-')
		{
			if (!isNegative && !isPositive && !foundNumber)
				isNegative = true;
			else if (foundNumber)
				return isNegative ? result * -1 : result;
			else
				return 0;
		}
		else if (str[i] == '+')
		{
			if (!isPositive && !isNegative && !foundNumber)
				isPositive = true;
			else if (foundNumber)
				return isNegative ? result * -1 : result;
			else
				return 0;
		}
		else if (str[i] >= '0' && str[i] <= '9')
		{
			long r = (long)result * 10;
			r += str[i] - '0';
			if (isNegative)
				r *= -1;
			if (r >= numeric_limits<int>::max())
				return numeric_limits<int>::max();
			else if (r <= numeric_limits<int>::min())
				return numeric_limits<int>::min();
			result *= 10;
			result += str[i] - '0';
			foundNumber = true;
		}
		else if (foundNumber || isNegative || isPositive)
		{
			if (foundNumber)
				return isNegative ? result * -1 : result;
			else
				return 0;
		}
		else if (str[i] != ' ')
			return 0;
	}
	if (isNegative)
		result *= -1;
	return result;
}
// 1234.5678
double round(double num, int n)
{
	uint64_t tmp, tmp1;
	tmp = num * pow(10, n + 1);
	tmp1 = num * pow(10, n);
	if (tmp % 10 >= 5)
		tmp1++;
	return tmp1 / pow(10, n);
}
long KthNumberWith357PrimeFactors(long n)
{
	long value = 1;
	if (n > 0)
	{
		queue<long> three, five, seven;
		three.push(3);
		five.push(5);
		seven.push(7);
		for (--n; n > 0; n--)
		{
			value = min(three.front(), min(five.front(), seven.front()));
			if (value == seven.front())
				seven.pop();
			else
			{
				if (value == five.front())
					five.pop();
				else
				{
					three.pop();
					three.push(value * 3);
				}
				five.push(value * 5);
			}
			seven.push(value * 7);
		}
	}
	return value;
}
void KDTreeTests()
{
	vector<vector<long>> coordinates{ { 2, 3 },{ 5, 4 },{ 9, 6 },{ 4, 7 },{ 8, 1 },{ 7, 2 } };
	KDTree<long> kdTree(coordinates);
	kdTree.PrintTree();
}
/*
 * Perform a down-heap or heapify-down operation for a max-heap
 * Index start from 0
 */
void MaxHeapifyDown(vector<long>& data, size_t start)
{
	size_t left = 2 * start + 1;
	size_t right = 2 * start + 2;
	size_t max = start;
	if (left < data.size() && data[left] > data[max])
		max = left;
	if (right < data.size() && data[right] > data[max])
		max = right;
	if (max != start)
	{
		swap(data[start], data[max]);
		MaxHeapifyDown(data, max);
	}
}
/*
 * Perform a down-heap or heapify-down operation for a min-heap
 * Index start from 0
 */
void MinHeapifyDown(vector<long>& data, size_t start)
{
	size_t left = 2 * start + 1;
	size_t right = 2 * start + 2;
	size_t min = start;
	if (left < data.size() && data[left] < data[min])
		min = left;
	if (right < data.size() && data[right] < data[min])
		min = right;
	if (min != start)
	{
		swap(data[start], data[min]);
		MinHeapifyDown(data, min);
	}
}
void trim(string& str)
{
	size_t i = 0, j = 0;
	for (i = 0; i < str.size(); i++)
	{
		if (str[i] == ' ')
		{
			if (i > 0 && str[i - 1] != ' ')
				str[j++] = str[i];
		}
		else
			str[j++] = str[i];
	}
	for (; j < str.size(); j++)
		str[j] = ' ';
}
size_t minDiffPairs(vector<long>& numbers, long diff)
{
	set<long> pairs;
	size_t count = 0;
	ranges::sort(numbers);
	if (numbers.size() < 2)
		return 0;
	size_t offset = 1;
	for (size_t i = 0; i < numbers.size(); i++)
	{
		if (!pairs.count(i))
		{
			int num = numbers[i];
			for (size_t j = offset; j < numbers.size(); j++)
			{
				if (!pairs.count(j) && abs(numbers[i] - numbers[j]) >= diff)
				{
					offset = j + 1;
					pairs.insert(i);
					pairs.insert(j);
					break;
				}
			}
		}
	}
	return pairs.size() / 2;
}
vector<char> AddVectors(vector<char>& a, vector<char>& b)
{
	char carry = 0;
	vector<char> result;
	vector<char>::reverse_iterator aIt = a.rbegin();
	vector<char>::reverse_iterator bIt = b.rbegin();
	for (; aIt != a.rend() && bIt != b.rend(); aIt++, bIt++)
	{
		result.push_back((*aIt + *bIt + carry) % 10);
		carry = (*aIt + *bIt + carry) / 10;
	}
	if (aIt != a.rend())
	{
		result.push_back((*aIt + carry) % 10);
		carry = (*aIt + carry) / 10;
	}
	if (bIt != b.rend())
	{
		result.push_back((*bIt + carry) % 10);
		carry = (*bIt + carry) / 10;
	}
	if (carry > 0)
		result.push_back(carry);
	reverse(result.begin(), result.end());
	return result;
}
template <typename A, typename B>
pair<B, A> flip_pair(const pair<A, B>& p)
{
	return pair<B, A>(p.second, p.first);
}
/* https://stackoverflow.com/questions/79916950/how-to-declare-and-define-a-generic-template-flip-map-function#79916950
 * B is the map's ::mapped_type
 */
template <typename A, typename B, typename Cmp>
multimap<B, A, Cmp> flip_map(const map<A, B>& src, Cmp cmp)
{
	// using multimap's std::from_range constructor overload
	return { from_range, src | views::transform(flip_pair<A, B>), cmp };
}
/* Divide the array(+ve and -ve numbers) into two parts such that the average of both the parts is equal.
 *
 * Assume that such splitting exists.
 *
 * Let then N be array length, Sum - sum of entire array, P - sum of one part of items, K - count of numbers in that part.
 * Let's write equations for averages in both parts of array:
 *
 * P / K = (Sum - P) / (N - K)
 * P * (N - K) = K * (Sum - P)
 * P * N - P * K = K * Sum - K * P
 * P * N = K * Sum
 * P = K * Sum / N
 */
void EqualAverageDivide(vector<long>& data, vector<long>& left)
{
	long sum = 0, P = 0;
	size_t N = data.size(), K;
	// Sort the data
	ranges::sort(data);
	sum = parallel_reduce(
		blocked_range<size_t>(0, data.size()), 0,
		[&](tbb::blocked_range<size_t> const& r, long running_total)
		{
			for (size_t i = r.begin(); i < r.end(); i++)
				running_total += data[i];
			return running_total;
		},
		plus<long>());
	for (K = 1; K < (N - K); K++)
	{
		if (((K * sum) % N)) //  check if such P can be integer (we operate with array of integers).
			continue;
		// picking K integers with sum of P from sorted array of integers
		P = K * sum / N;
		if (GetSum(data, K, P, 0, left))
			break;
	}
}
bool GetSum(vector<long>& data, size_t K, long P, size_t index, vector<long>& left)
{
	if (!P)
		return !K;
	else if (!K)
		return !P;
	else if (index >= data.size())
		return false;
	for (size_t i = index; i < data.size(); i++)
	{
		if (GetSum(data, K - 1, P - data[i], i + 1, left))
		{
			left.push_back(data[i]);
			return true;
		}
	}
	return false;
}
// Question was "Given a pattern and a string input - find if the string follows the same pattern and return 0 or 1.
// Examples:
// 1) Pattern: "abba" (.+)(.+)\\2\\1 input : "redbluebluered" should return 1.
// 2) Pattern: "aaaa" (.+)\\1\\1\\1  input : "asdasdasdasd" should return 1.
// 3) Pattern: "aabb" (.+)\\1(.+)\\2 input : "xyzabcxyzabc" should return 0.
// 3) Pattern: "abab" (.+)(.+)\\1\\2 input : "xyzabcxyzabc" should return 1.
bool match(string const& pattern, string const& input)
{
	map<char, long> patternCount;
	ostringstream regexStr;
	long captureGroup = 0;
	for (string::const_iterator it = pattern.begin(); it != pattern.end(); it++)
	{
		if (patternCount.count(*it))
			regexStr << "\\" << patternCount[*it];
		else
		{
			patternCount.emplace(*it, ++captureGroup);
			regexStr << "(.+)";
		}
	}
	return regex_match(input.begin(), input.end(), regex(regexStr.str()));
}
string EncodeString(string str)
{
	ostringstream oss;
	map<char, long> codes;
	long code = 0;
	for (string::iterator it = str.begin(); it != str.end(); it++)
	{
		if (!codes.count(*it))
			codes.emplace(*it, code++);
		oss << codes[*it];
	}
	return oss.str();
}
// Given a pattern and a dictionary, print out all the strings which match the pattern
// where a char in the pattern maps uniquely to a char in the dictionary.
// Eg: 'abc' <'cdf', 'too', 'hgfdt', 'paa'> => 'cdf'
// Eg: 'acc' <'cdf', 'too', 'hgfdt', 'paa'> => 'too', 'paa'
void FindPattern(string pattern, set<string>& dictionary, set<string>& result)
{
	string encodedPattern = EncodeString(pattern);
	for (set<string>::iterator it = dictionary.begin(); it != dictionary.end(); it++)
		if (it->size() == pattern.size() && !encodedPattern.compare(EncodeString(*it)))
			result.insert(*it);
}
string GetRange(vector<long>& input)
{
	ostringstream oss;
	vector<long> numbers(input);
	ranges::sort(numbers);
	if (!numbers.empty())
	{
		size_t first = 0;
		for (size_t i = 1; i < numbers.size(); i++)
			if ((numbers[i] - numbers[i - 1]) > 1)
			{
				oss << numbers[first];
				if (first != i - 1)
					oss << " - " << numbers[i - 1] << ", ";
				else
					oss << ", ";
				first = i;
			}
		oss << numbers[first];
		if (first != numbers.size() - 1)
			oss << " - " << numbers.back();
	}
	return oss.str();
}
/* https://leetcode.com/problems/merge-intervals/
 * 100%
 */
vector<vector<long>> MergeIntervals(vector<vector<long>>& intervals)
{
	vector<vector<long>> result;
	// Sort the 2D vector in ascending order of the first element.
	ranges::sort(intervals, [](const vector<long>& a, const vector<long>& b)
		{ return a[0] < b[0]; });
	for (size_t i = 0; i < intervals.size(); i++)
	{
		if (!i)
			result.push_back(intervals[i]);
		else if (intervals[i][1] < result.back()[0] || intervals[i][0] > result.back()[1]) // New interval
			result.push_back(intervals[i]);
		else if (intervals[i][0] <= result.back()[0])
		{
			result.back()[0] = intervals[i][0];
			if (intervals[i][1] >= result.back()[1])
				result.back()[1] = intervals[i][1];
		}
		else if (intervals[i][0] <= result.back()[1] && intervals[i][1] > result.back()[1])
			result.back()[1] = intervals[i][1];
	}
	return result;
}
bool IsSparseNumber(long i)
{
	long previous2digits = 0;
	for (; i > 0; i = i >> 2)
	{
		if (((i & 3) == 1 && previous2digits == 2) || (i & 3) == 3)
			return false;
		previous2digits = i & 3;
	}
	return true;
}
long NextSparseNumber(long number)
{
	long i = number;
	long shift;
	for (shift = 0; i > 0; shift++, i = i >> 1)
	{
		if (!(i & 3))
			return i + (1 << shift);
		else if ((i & 7) == 1)
			return 1 << (shift + 1) > number ? 1 << (shift + 1) : number - (1 << shift) + (1 << (shift + 1));
	}
	return !number ? 1 : 1 << (shift + 1);
}
// a and b are streams of integer from LSB to MSB
// Assume a >= b
string subtract(istream& a, istream& b)
{
	ostringstream oss;
	char i, j;
	while (b.read(&j, 1))
	{
		a.read(&i, 1);
		oss << i - j;
	}
	cout << "Result : " << oss.str() << endl;
	return oss.str();
}
void split(string const& s, char delim, vector<string>& elems)
{
	stringstream ss(s);
	string item;
	while (getline(ss, item, delim))
		elems.push_back(item);
}
/*
 * This is a dog
 * n:2 i:[0,2]
 * i:0 j:[0,1] s: "This is", ngrams: ["This is"]
 * i:1 j:[1,2] s: "is a", ngrams: ["This is", "is a"]
 * i:2 j:[2,3] s: "a dog" ngrams: ["This is", "is a", "a dog"]
 */
set<string> process(string const& str, int n)
{
	vector<string> words;
	set<string> ngrams;
	::split(str, ' ', words);
	for (size_t i = 0; i <= words.size() - n; i++) // i: 0, 1
	{
		string s;
		for (size_t j = i; j < (i + n); j++)
		{ // j: [0,2] [1,3]: "This is a", "is a dog"
			s.append(words[j]);
			if (j != i + n - 1)
				s.append(" ");
		}
		ngrams.emplace(s);
	}
	return ngrams;
}
set<string> intersectionNgram(string const& str1, string const& str2, int n)
{
	set<string> result;
	set<string> ngrams1 = process(str1, n);
	if (ngrams1.empty())
		return result;
	cout << "str1 " << n << "-grams: ";
	for (set<string>::const_iterator it = ngrams1.begin(); it != ngrams1.end(); it++)
		cout << quoted(*it) << ", ";
	cout << endl;
	set<string> ngrams2 = process(str2, n);
	cout << "str2 " << n << "-grams: ";
	for (set<string>::const_iterator it = ngrams2.begin(); it != ngrams2.end(); it++)
		cout << quoted(*it) << ", ";
	cout << endl;
	set_intersection(ngrams1.begin(), ngrams1.end(), ngrams2.begin(), ngrams2.end(), inserter(result, result.begin()));
	return result;
}
vector<int> Increment(vector<int>& data)
{
	int j = 1;
	vector<int> result;
	for (vector<int>::reverse_iterator it = data.rbegin(); it != data.rend(); it++)
	{
		j += *it;
		if (j < 10)
		{
			result.push_back(j);
			j = 0;
		}
		else
		{
			result.push_back(j - 10);
			j = 1;
		}
	}
	if (j == 1)
		result.push_back(j);
	reverse(result.begin(), result.end());
	return result;
}
vector<string> numbersegments(vector<long>& data)
{
	ostringstream oss;
	vector<string> result;
	oss << data.front();
	for (vector<long>::iterator it = data.begin(); it != data.end(); it++)
		if (it == (data.end() - 1) || *it != (*(it + 1) - 1))
		{
			if (!oss.str().empty())
				oss << '-';
			oss << *it;
			result.push_back(oss.str());
			oss.str("");
		}
		else if (oss.str().empty())
			oss << *it;
	return result;
}
/*
sizeof(void*) = 4
Align 4: alignment - 1 = 3
1 : 1 + 3 = 4 / 4 = 1
2 : 2 + 3 = 5 / 4 = 1
3 : 3 + 3 = 6 / 4 = 1
4 : 4 + 3 = 7 / 4 = 1

5 : 5 + 3 = 8 / 4 = 2
6 : 6 + 3 = 9 / 4 = 2
7 : 7 + 3 = 10 / 4 = 2
8 : 8 + 3 = 11 / 4 = 2

9 : 9 + 3 = 12 / 4 = 3
10 : 10 + 3 = 13 / 4 = 3
*/
void* alignedMalloc(size_t size, size_t alignment)
{
	size_t bytes = alignment / 8;
	return malloc(size + (size % bytes) / bytes);
}
void alignedFree(void** p)
{
	free(*p);
	*p = nullptr;
}
template <typename URNG>
void TestURNG(URNG& urng)
{
	// Uniform distribution used with vector
	// Distribution is [-5, 5] inclusive
	uniform_int_distribution<long> dist(-5, 5);
	vector<long> v(20);
	ranges::generate(v, [&]
		{ return dist(urng); });
	cout << "Randomized vector: ";
	ranges::copy(v, ostream_iterator<long>(cout, " "));
	cout << endl;

	// Shuffle an array.
	// Notice that shuffle() takes an URNG, not a distribution
	vector<string> strings = { { "H", "He", "Li", "Be", "B", "C", "N", "O", "F",
							   "Ne", "Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca", "Sc",
							   "Ti", "V", "Cr", "Mn", "Fe" } };
	ranges::shuffle(strings, urng);
	cout << "Randomized vector<string>: ";
	ranges::copy(strings, ostream_iterator<string>(cout, " "));
	cout << endl;
}
void TestRandom()
{
	// First run: non-seedable, non-deterministic URNG random_device
	// Slower but crypto-secure and non-repeatable.
	random_device device;
	cout << "Using random_device URNG:" << endl;
	uniform_int_distribution<long> dist(-5, 5);
	vector<long> v(20);
	ranges::generate(v, [&]
		{ return dist(device); });
	TestURNG(device);

	// Second run: simple integer seed. Repeatable results
	cout << "Using constant-seed mersene twister engine URNG:" << endl;
	mt19937_64 constant_seed_mersene_twister_engine{ 12345 };
	TestURNG(constant_seed_mersene_twister_engine);

	// Third run: random_device as seed; different each run.
	// Desirable for most purposes
	cout << "Using non-deterministic-seed mersene twister engine URNG:" << endl;
	mt19937_64 non_deterministic_seed_mersene_twister_engine{ device() };
	TestURNG(non_deterministic_seed_mersene_twister_engine);

	// Fourth run: "warm-up" sequence as as seed; different each run.
	// Advanced uses. Allows more than 32 bits of randomness.
	cout << "Using non-deterministic-seed \"warm-up\" sequence mersene twister engine URNG" << endl;
	vector<unsigned int> seeds(mt19937_64::state_size);
	cout << "mt19937_64::state_size: " << mt19937_64::state_size << endl;
	ranges::generate_n(seeds.begin(), mt19937_64::state_size, ref(device));
	seed_seq sequence(seeds.begin(), seeds.end());
	mt19937_64 non_deterministic_seed_sequence_mersene_twister_engine{ sequence };
	TestURNG(non_deterministic_seed_sequence_mersene_twister_engine);

	/*
	permuted congruential generator-64 (PCG64)
	https://www.pcg-random.org/using-pcg-cpp.html
	https://github.com/brt-v/pcg-cpp
	*/
	// Seed with a real random value, if available
	pcg_extras::seed_seq_from<random_device> seed_source;
	// Make a random number engine
	pcg64 rng(seed_source);
	TestURNG(rng);
}
long concat(vector<long>& data)
{
	ostringstream oss;
	ranges::sort(data, [](long i, long j) -> bool
		{
			ostringstream a, b;
			a << i << j;
			b << j << i;
			return a.str() < b.str(); });
	for (vector<long>::reverse_iterator it = data.rbegin(); it != data.rend(); it++)
		oss << *it;
	long result;
	istringstream(oss.str()) >> result;
	return result;
}
long MaxLengths(vector<string>& data)
{
	ranges::sort(data, [](string a, string b)
		{ return a.size() > b.size(); });
	for (vector<string>::const_iterator it = data.begin(); it != data.end(); it++)
		for (vector<string>::const_iterator it1 = it + 1; it1 != data.end(); it1++)
		{
			size_t i = 0;
			for (; i < it1->size(); i++)
				if (it->find(it1[i]) != string::npos) // Check if *it has it1[i] character
					break;
			if (i != it1->size() - 1)
				return it->size() * it1->size();
		}
	return 0;
}
void ExceptionTest()
{
	try
	{
		try
		{
			ErrorDerived e("First throw");
			cout << "Inner throw e..." << endl;
			throw e;
		}
		catch (Error e)
		{
			cout << "Inner catch, &e: " << &e << " msg: " << e.msg_ << endl;
			cout << "Inner re-throw..." << endl;
			throw; // Throw the original e
		}
	}
	catch (Error e)
	{
		cout << "Outer catch, &e: " << &e << " msg: " << e.msg_ << endl;
	}
	cout << "------------" << endl;
	try
	{
		try
		{
			ErrorDerived e("First throw");
			cout << "Inner throw e..." << endl;
			throw e;
		}
		catch (Error e)
		{
			cout << "Inner catch, &e: " << &e << " msg: " << e.msg_ << endl;
			cout << "Inner re-throw..." << endl;
			e.msg_ = "Second Throw";
			throw; // throw the original e
		}
	}
	catch (Error e)
	{
		cout << "Outer catch, &e: " << &e << " msg: " << e.msg_ << endl;
	}
	cout << "------------" << endl;
	try
	{
		try
		{
			ErrorDerived e("First throw");
			cout << "Inner throw e..." << endl;
			throw e;
		}
		catch (Error e)
		{
			cout << "Inner catch, &e: " << &e << " msg: " << e.msg_ << endl;
			cout << "Inner re-throw e..." << endl;
			throw e; // Throw the new e
		}
	}
	catch (Error e)
	{
		cout << "Outer catch, &e: " << &e << " msg: " << e.msg_ << endl;
	}
	cout << "------------" << endl;
	try
	{
		try
		{
			ErrorDerived e("First throw");
			cout << "Inner throw e..." << endl;
			throw e;
		}
		catch (Error e)
		{
			cout << "Inner catch, &e: " << &e << " msg: " << e.msg_ << endl;
			cout << "Inner re-throw e..." << endl;
			e.msg_ = "Second throw";
			throw e; // Throw the new e
		}
	}
	catch (Error e)
	{
		cout << "Outer catch, &e: " << &e << " msg: " << e.msg_ << endl;
	}
}
// Count number of '1' bits
size_t Count1Bits(long a)
{
	size_t count = 0;
	for (long i = 1; i <= a; i <<= 1)
		if (i & a)
			count++;
	return count;
}
// Count number of '1' bits
size_t Count1Bits(long a, set<size_t>& positions)
{
	size_t count = 0;
	for (long i = 1, j = 0; i <= a; i <<= 1, j++)
		if (i & a)
		{
			count++;
			positions.emplace(j);
		}
	return count;
}
/* Returns a sequence of bit patterns with increasing number of '1' bits
 * k: total number of bits in the bit patterns
 */
void BitCombinations(size_t k, vector<long>& result)
{
	for (size_t i = 0; i <= k; i++)
		for (long j = (1 << i) - 1; j < (1 << k); j++)
			if (Count1Bits(j) == i)
				result.push_back(j);
}
/*
Number of binary bits needed in a number to represent number 'n'
0: 0

1: 1 (1)

2: 10 (2)
3: 11 (2)

4: 100 (3)
5: 101 (3)
6: 110 (3)
7: 111 (3)

8: 1000 (4)
9: 1001 (4)
10:1010 (4)

log2(0) = -inf, ceil(log2(0)) = -inf, floor(log2(0)) = -inf
log2(1) = 0.000000, ceil(log2(1)) = 0.000000 + 1 = 1

log2(2) = 1.000000, ceil(log2(2)) = 1.000000 + 1 = 2
log2(3) = 1.584963, ceil(log2(3)) = 2.000000 + 0 = 2

log2(4) = 2.000000, ceil(log2(4)) = 2.000000 + 1 = 3
log2(5) = 2.321928, ceil(log2(5)) = 3.000000 + 0 = 3
log2(6) = 2.584963, ceil(log2(6)) = 3.000000 + 0 = 3
log2(7) = 2.807355, ceil(log2(7)) = 3.000000 + 0 = 3

log2(8) = 3.000000, ceil(log2(8)) = 3.000000 + 1 = 4
log2(9) = 3.169925, ceil(log2(9)) = 4.000000 + 0 = 4
===
log2(0) = -inf, ceil(log2(0)) = -inf, floor(log2(0)) = -inf
log2(1) = 0.000000, floor(log2(1)) = 0.000000 + 1 = 1

log2(2) = 1.000000, floor(log2(2)) = 1.000000 + 1 = 2
log2(3) = 1.584963, floor(log2(3)) = 1.000000 + 1 = 2

log2(4) = 2.000000, floor(log2(4)) = 2.000000 + 1 = 3
log2(5) = 2.321928, floor(log2(5)) = 2.000000 + 1 = 3
log2(6) = 2.584963, floor(log2(6)) = 2.000000 + 1 = 3
log2(7) = 2.807355, floor(log2(7)) = 2.000000 + 1 = 3

log2(8) = 3.000000, floor(log2(8)) = 3.000000 + 1 = 4(9 choices)
log2(9) = 3.169925, floor(log2(9)) = 3.000000 + 1 = 4(10 choices)
*/
size_t BitCount(size_t n)
{
	return !n ? 0 : floor(log2(n)) + 1;
}
/*
Number of binary bits needed in a number to represent n number of choices. 1 bit provides 2 choices of 0/1.
1: 1 (1)
2: 0 1 (1)

3: 0 01 10 (2)
4: 0 01 10 11 (2)

5: 0 01 10 11 100 (3)
6: 0 01 10 11 100 101 (3)
7: 0 01 10 11 100 101 110 (3)
8: 0 01 10 11 100 101 110 111 (3)

9: 0 01 10 11 100 101 110 111 1000 (4)
10:0 01 10 11 100 101 110 111 1000 1001 (4)

log2(0) = -inf, ceil(log2(0)) = -inf, floor(log2(0)) = -inf
log2(1) = 0.000000, ceil(log2(1)) = 0.000000
log2(2) = 1.000000, ceil(log2(2)) = 1.000000

log2(3) = 1.584963, ceil(log2(3)) = 2.000000
log2(4) = 2.000000, ceil(log2(4)) = 2.000000

log2(5) = 2.321928, ceil(log2(5)) = 3.000000
log2(6) = 2.584963, ceil(log2(6)) = 3.000000
log2(7) = 2.807355, ceil(log2(7)) = 3.000000
log2(8) = 3.000000, ceil(log2(8)) = 3.000000

log2(9) = 3.169925, ceil(log2(9)) = 4.000000
===
log2(1) = 0.000000, floor(log2(1)) = 0.000000 + 1 = 1(2 choices)

log2(2) = 1.000000, floor(log2(2)) = 1.000000 + 1 = 2(3 choices)
log2(3) = 1.584963, floor(log2(3)) = 1.000000 + 1 = 2(4 choices)

log2(4) = 2.000000, floor(log2(4)) = 2.000000 + 1 = 3(5 choices)
log2(5) = 2.321928, floor(log2(5)) = 2.000000 + 1 = 3(6 choices)
log2(6) = 2.584963, floor(log2(6)) = 2.000000 + 1 = 3(7 choices)
log2(7) = 2.807355, floor(log2(7)) = 2.000000 + 1 = 3(8 choices)

log2(8) = 3.000000, floor(log2(8)) = 3.000000 + 1 = 4(9 choices)
log2(9) = 3.169925, floor(log2(9)) = 3.000000 + 1 = 4(10 choices)

log2 works on doubles, which have 53 bits of precision. So for n above 2⁵³, converting n to a double can round it. For n = 2⁵³ + 1, it rounds down to 2⁵³ and you get 53 instead of 54:
n = 2⁵³ + 1:   ceil(log2(n)) = 53,   bit_width(n - 1) = 54 ✓
*/
size_t BitCountOfNChoices(size_t n)
{
	return n <= 1 ? n : bit_width(n - 1); // #bits to number n choices 0 .. n-1
}
/* https://leetcode.com/problems/gray-code/
 * 100%
 */
vector<size_t> grayCode(size_t n)
{
	// 00, 01
	// 10, 10
	// 00 01 11 10

	// 000, 001
	// 010, 010
	// 100, 100
	// 000 001 011 010 110 111
	size_t i = 1;
	vector<size_t> result;
	result.push_back(0);
	for (; n > 0; n--, i <<= 1)
		for (int j = result.size() - 1; j >= 0; j--)
			result.push_back(result[j] | i);
	return result;
}
void OrderedMergedCombinations(set<string>& result, string const& s1, string const& s2, string cur)
{
	if (s1.empty() && s2.empty())
	{
		result.insert(cur);
		return;
	}
	else if (s1.empty() || s2.empty())
	{
		result.insert(s1.empty() ? cur + s2 : cur + s1);
		return;
	}
	/*
	 * s1: Hey, ey,    y,  ""
	 * s2: Bob, Bob, Bob, Bob
	 * cur: "",  H,   He, Hey  => HeyBob
	 *                     ""
	 *                     ob
	 *                    HeBy => HeByob
	 *                     ""
	 *                      b
	 *                  HeBoy  => HeBoyb
	 *                     ""
	 *                     ""
	 *                  HeBoby => HeBoby
	 */
	for (size_t i = 0; i <= s2.size(); i++) // Same result as below
		OrderedMergedCombinations(result, s1.substr(1, s1.size() - 1), s2.substr(i, s2.size() - i), cur + s2.substr(0, i) + s1[0]);
	// for (size_t i = 0; i <= s1.size(); i++) // Same result as above
	//	OrderedMergedCombinations(result, s1.substr(i, s1.size() - i), s2.substr(1, s2.size() - 1), cur + s1.substr(0, i) + s2[0]);
}
/*A zero-indexed array A consisting of N integers is given. A triplet(P, Q, R) is triangular if it is possible to build a triangle with sides of lengths A[P], A[Q] and A[R].
 * In other words, triplet(P, Q, R) is triangular if 0 ≤ P < Q < R < N and:
 *
 * A[P] + A[Q] > A[R],
 * A[Q] + A[R] > A[P],
 * A[R] + A[P] > A[Q].
 *
 * For example, consider array A such that :
 * A[0] = 10    A[1] = 2    A[2] = 5
 * A[3] = 1     A[4] = 8    A[5] = 12
 * There are four triangular triplets that can be constructed from elements of this array, namely(0, 2, 4), (0, 2, 5), (0, 4, 5), and (2, 4, 5).
 */
size_t CountTriangles(vector<long>& data)
{
	size_t result = 0;
	if (data.size() < 3)
		return 0;
	for (size_t i = 0; i < data.size(); i++)
	{
		for (size_t j = i + 1; j < data.size(); j++)
		{
			for (size_t k = j + 1; k < data.size(); k++)
			{
				if (data[i] + data[j] > data[k] &&
					data[j] + data[k] > data[i] &&
					data[k] + data[i] > data[j])
					result++;
			}
		}
	}
	return result;
}
string decimal_to_binary(long decimal)
{
	if (decimal > 0)
	{
		ostringstream oss;
		long remainder = decimal % 2;
		oss << decimal_to_binary(decimal / 2);
		oss << remainder;
		return oss.str();
	}
	return "0";
}
int64_t binary_to_decimal(string const& binary)
{
	int64_t result = 0;
	size_t shift = 0;
	for (long i = binary.size() - 1; i >= 0; i--)
	{
		if (binary[i] == '1')
			result += (1 << shift);
		if (binary[i] == '0' || binary[i] == '1')
			shift++;
	}
	return result;
}
void decimal_to_binary(int64_t decimal, vector<bool>& binary, size_t width)
{
	binary.resize(width, false);
	for (long i = width - 1; i >= 0 && decimal; i--)
	{
		binary[i] = decimal & 1;
		decimal >>= 1;
	}
}
/* Find longest sequence of zeros in binary representation of an integer.
 * 9: 1001 => 2
 * 529: 1000010001  => 4
 * 32: 100000 => 0
 */
size_t binary_gap(long n)
{
	bool start = false;
	int count = 0, max = 0;
	bitset<32> x(n);
	for (size_t i = 0; i < x.size(); i++)
	{
		if (start && !x[i])
			count++;
		else if (x[i] == 1)
		{
			if (count > max)
				max = count;
			count = 0;
			start = true;
		}
	}
	return max;
}
/*
 * For a given array A of N integers and a sequence S of N integers from the set{ −1, 1 }, we define val(A, S) as follows:
 * val(A, S) = | sum{ A[i] * S[i] for i = 0..N−1 } |
 * (Assume that the sum of zero elements equals zero.)
 * For a given array A, we are looking for such a sequence S that minimizes val(A, S).
 * Write a function that, given an array A of N integers, computes the minimum value of val(A, S) from all possible values of val(A, S) for all possible sequences S of N integers from the set{ −1, 1 }.
 * For example, given array:
 * A = { 1,5, 2,-2}
 * S = {-1,1,-1, 1}
 * val:{-1,5, 2, 0}
 * your function should return 0, since for S = [−1, 1, −1, 1], val(A, S) = 0, which is the minimum possible value.
 */
long MinAbsSum(vector<long>& data)
{
	long sum = 0;
	long min = numeric_limits<long>::max();
	for (size_t i = 0; i < (1uz << data.size()); i++)
	{
		vector<bool> binary;
		decimal_to_binary(i, binary, data.size()); // Permutations of {-1,1} for all the bit patterns
		for (size_t j = 0; j < binary.size(); j++)
			sum += (binary[j] ? -1 : 1) * data[j];
		if (abs(sum) < min)
			min = abs(sum);
		sum = 0;
	}
	return min;
}
/*
 * You are a game developer working on a game that randomly generates levels. A level is an undirected graph of rooms, each connected by doors.
 * The player starts in one room, and there is a treasure in another room. Some doors are locked, and each lock is opened by a unique key.
 * A room may contain one of those unique keys, or the treasure, or nothing. Implement a representation for a level and write code that,
 * given a level and starting room, returns true if the treasure can be reached by the player—likely requiring them to find certain other keys first—or
 * false if there is no solution.
 */
void PlayTreasureGame()
{
	TreasureGame game;
	Room a(false), b(1), c(3), d(-1), e(2), f(true);
	a.addDoor(&b);
	b.addDoor(&c, 6);
	a.addDoor(&c, 1);
	a.addDoor(&d, 1);
	d.addDoor(&e, 3);
	e.addDoor(&f, 7);
	// cout << "Start with room a " << game.hasTreasure(&a) << endl;
	assert(!game.hasTreasure(&a));
	c.addDoor(&f, 2);
	// cout << "Start with room a " << game.hasTreasure(&a) << endl;
	assert(game.hasTreasure(&a));
}
/* Given a matrix of N * M, given the coordinates(x, y) present in a matrix,
 * Find the number of paths that can reach(0, 0) from the(x, y) points with k steps(requires exactly k, k> = 0)
 * From each point you can go up, down, left and right in four directions.
 *  https://www.geeksforgeeks.org/check-if-it-is-possible-to-move-from-0-0-to-x-y-in-exactly-k-steps/
 * For example, the following matrix :
 * ----------
 * 0 0 0 0 0
 * 0 0 0 0 0
 * 0 0 0 0 0
 * 0 0 0 0 0
 * (x, y) = (1, 1), k = 2, the output is 2
 */
const long moves[][2] = { { 0, 1 },{ 0, -1 },{ 1, 0 },{ -1, 0 } };
size_t countPaths(size_t m, size_t n, size_t x, size_t y, size_t k)
{
	// It is clear that the shortest path to reach (0, 0) from (x, y) will be minMoves = (|x| + |y|)
	// if K ≥ minMoves then after reaching (0, 0) in minMoves number of moves the remaining (K – minMoves) number of moves have to be even in order to
	// remain at that point for the rest of the moves.
	size_t minMoves = x + y;
	if (k >= minMoves && !((k - minMoves) % 2) && x < m && y < n)
	{
		if (!k && !x && !y)
			return 1;
		size_t sum = 0;
		// cout << "sizeof(moves): " << sizeof(moves) << ", sizeof(decltype(moves[0])): " << sizeof(decltype(moves[0])) << endl;
		for (size_t i = 0; i < sizeof(moves) / sizeof(decltype(moves[0])); i++)
			sum += countPaths(m, n, x + moves[i][0], y + moves[i][1], k - 1);
		return sum;
	}
	return 0;
}
vector<shared_ptr<Node<string>>> shortest_cycle_path(shared_ptr<Node<string>> node)
{
	map<shared_ptr<Node<string>>, shared_ptr<Node<string>>> parents;
	deque<shared_ptr<Node<string>>> q(1, node);
	for (; !q.empty();)
	{
		shared_ptr<Node<string>> n = q.front();
		q.pop_front();
		for (set<shared_ptr<Node<string>>>::const_iterator it = n->AdjacentsStart(); it != n->AdjacentsEnd(); it++)
			if (!parents.count(*it))
			{
				parents.emplace(*it, n);
				if (*it == node)
				{
					q.clear();
					break;
				}
				else
					q.push_back(*it);
			}
	}
	// Build path
	vector<shared_ptr<Node<string>>> path;
	shared_ptr<Node<string>> current = node;
	do
	{
		path.push_back(current);
		current = parents[current];
	} while (current && current != node);
	if (path.size() == 1 && !current) // current == nullptr : no cycle
		path.clear();
	reverse(path.begin(), path.end());
	return path;
}
// given a binary array, you can flip 0 -> 1 or 1 -> 0 to make all the 1
// are in the left part and all the 0 to the right part, return the minimun flip required
// example 1
// 1011000  -> 1111000 only need one flip 0 -> 1
// example 2
// 00001 -> 10000 require 2 flips
int findMinFlip(vector<int>& binary)
{
	size_t count = 0, last_left = -1, last_right = -1;
	size_t left = 0, right = binary.size() - 1;
	for (; left < right;)
	{
		if (!binary[left])
			last_left = left;
		else if (last_left != -1 && last_left != left)
		{
			count += left - last_left;
			last_left = -1;
		}
		if (binary[right] == 1)
			last_right = right;
		else if (last_right != -1 && last_right != right)
		{
			count += last_right - right;
			last_right = -1;
		}
		left++;
		right--;
	}
	if (last_left != -1 && last_left != left)
		count += left - last_left;
	if (last_right != -1 && last_right != right)
		count += last_right - right;
	return count;
}
// The matrix is valid if there is no consecutive 3 elements with the same value.
bool IsValidMatrix(vector<vector<char>> const& data)
{
	for (size_t row = 0; row < data.size(); row++)
		for (size_t col = 0; col < data[row].size(); col++)
		{
			if (row <= (data.size() - 3) && data[row][col] == data[row + 1][col] && data[row][col] == data[row + 2][col])
				return false;
			if (col <= (data[row].size() - 3) && data[row][col] == data[row][col + 1] && data[row][col] == data[row][col + 2])
				return false;
		}
	return true;
}
// https://app.codility.com/programmers/task/zig_zag_escape/
// Given a sequence S of integers, find a number of increasing sequences I such that every two consecutive elements in I appear in S, but on the opposite sides of the first element of I.
// Unfinished work!
// Task Score: 18 %
// Correctness: 44 %
// Performance: 0 %
size_t ZigZagEscape(vector<long>& data)
{
	vector<zigzag_t> zigzag;
	set<set<int>> result;
	for (size_t i = 0; i < data.size(); i++)
	{
		zigzag_t zz(i, data[i]);
		zigzag.push_back(zz);
	}
	ranges::sort(zigzag, {}, &zigzag_t::value);
	for (size_t i = 0; i < zigzag.size(); i++)
	{
		bool wasSmaller = false;
		bool isFirst = true;
		set<int> r;
		r.emplace(zigzag[i].value);
		result.emplace(r);
		for (size_t k = 1; k < (zigzag.size() - i); k++)
		{
			r.clear();
			r.emplace(zigzag[i].value);
			for (size_t j = i + k, isFirst = true; j < zigzag.size(); j++)
			{
				// cout << "i: " << i << ", j: " << j << ", k: " << k << endl;
				if (isFirst)
				{
					isFirst = false;
					wasSmaller = zigzag[j].index < zigzag[i].index;
					r.emplace(zigzag[j].value);
					// ranges::copy(r, ostream_iterator<size_t>(cout, " "));
					// cout << endl;
					result.emplace(r);
				}
				else if (wasSmaller && zigzag[j].index > zigzag[i].index)
				{
					wasSmaller = !wasSmaller;
					r.emplace(zigzag[j].value);
					// ranges::copy(r, ostream_iterator<size_t>(cout, " "));
					// cout << endl;
					result.emplace(r);
				}
				else if (!wasSmaller && zigzag[j].index < zigzag[i].index)
				{
					wasSmaller = !wasSmaller;
					r.emplace(zigzag[j].value);
					// ranges::copy(r, ostream_iterator<size_t>(cout, " "));
					// cout << endl;
					result.emplace(r);
				}
				else
				{
					set<int> tmp(r);
					tmp.erase(zigzag[j - 1].value);
					tmp.emplace(zigzag[j].value);
					result.emplace(tmp);
					// cout << "No result! i:" << zigzag[i].index << " " << zigzag[i].value << ", j: " << zigzag[j].index << " " << zigzag[j].value << endl;
				}
			}
		}
	}
#if 0
	cout << "Final: " << endl;
	for (set<set<int>>::const_iterator it = result.begin(); it != result.end(); it++) {
		ranges::copy(*it, ostream_iterator<size_t>(cout, " "));
		cout << endl;
	}
#endif
	return result.size();
}
size_t ZigZagEscape(vector<long>& data, set<string>& strResult)
{
	long current;
	vector<string> tmp;
	ostringstream oss;
	vector<long> left, right;
	for (size_t i = 0; i < data.size(); i++)
	{
		if (i > 0)
			left.assign(data.begin(), data.begin() + i);
		if (i != data.size() - 1)
			right.assign(data.begin() + i + 1, data.end());
		ranges::sort(left);
		ranges::sort(right);
		current = data[i];
		strResult.insert(to_string(current));
		// Start with left
		for (size_t j = 0; j < left.size(); j++)
		{
			if (left[j] > current)
			{
				if (right.empty())
				{
					oss << current << " " << left[j];
					strResult.insert(oss.str());
					oss.str("");
				}
				else
				{
					tmp = ZigZagEscape(left, right, j, 0, current, true);
					ranges::copy(tmp, inserter(strResult, strResult.end()));
				}
			}
		}
		// Start with right
		for (size_t j = 0; j < right.size(); j++)
		{
			if (right[j] > current)
			{
				if (left.empty())
				{
					oss << current << " " << right[j];
					strResult.insert(oss.str());
					oss.str("");
				}
				else
				{
					tmp = ZigZagEscape(left, right, 0, j, current, false);
					ranges::copy(tmp, inserter(strResult, strResult.end()));
				}
			}
		}
		// Clean up
		left.clear();
		right.clear();
	}
	return strResult.size();
}
vector<string> ZigZagEscape(vector<long>& left, vector<long>& right, size_t lIndex, size_t rIndex, long current, bool dir)
{ // 4, 6, 2, 1, 5
	long next;
	vector<string> result, tmp;
	ostringstream oss;
	if (dir && left.size())
	{ // left
		for (; lIndex < left.size(); lIndex++)
		{
			if (left[lIndex] > current)
			{
				next = left[lIndex];
				result.push_back(to_string(current));
				tmp = ZigZagEscape(left, right, lIndex, rIndex, next, !dir);
				if (!tmp.empty())
				{
					for (vector<string>::iterator it = tmp.begin(); it != tmp.end(); it++)
					{
						oss << current << " " << *it;
						result.push_back(oss.str());
						oss.str("");
					}
				}
				else
				{
					// Only take current value if the other side is empty.
					oss << current << " " << next;
					result.push_back(oss.str());
				}
				oss.str("");
			}
		}
	}
	else if (right.size())
		for (; rIndex < right.size(); rIndex++)
			if (right[rIndex] > current)
			{
				next = right[rIndex];
				result.push_back(to_string(current));
				tmp = ZigZagEscape(left, right, lIndex, rIndex, next, !dir);
				if (!tmp.empty())
				{
					for (vector<string>::iterator it = tmp.begin(); it != tmp.end(); it++)
					{
						oss << current << " " << *it;
						result.push_back(oss.str());
						oss.str("");
					}
				}
				else
				{
					oss << current << " " << next;
					result.push_back(oss.str());
				}
				oss.str("");
			}
	return result;
}
/* https://app.codility.com/demo/results/trainingCP4NRT-FE4/
 * https://leetcode.com/problems/minimum-swaps-to-make-sequences-increasing/discuss/119835/Java-O(n)-DP-Solution
 * 100%
 * index               0    1    2    3    4
 * A                   1    3    5    4    9
 * B                   1    2    3    7    10
 * swapRecord          0    1    2    1    2
 * fixRecord           0    0    0    2    1	(swap = 1)
 *
 * index               0    1    2    3    4
 * A                   1    3    5    4    9 (Impossible)
 * B                   1    2    3    10   8
 * swapRecord          0    1    2    1    2
 * fixRecord           0    0    0    2    2
 *
 * index               0    1    2    3    4
 * A                   1    3    5    10   9
 * B                   1    2    3    8    7 (Impossible)
 * swapRecord          0    1    2    1    2
 * fixRecord           0    0    0    0    0
 *
 * index               0    1    2
 * A                   1    3    5
 * B                   1    2    3
 * swapRecord          0    1    2
 * fixRecord           0    0    0 (swap = 0)
 *
 */
size_t IncreasingSequences(vector<long>& a, vector<long>& b)
{
	bool outOfSequence = false, isSwap = false;
	// swapRecord[i]: min swaps to make A[0:i] and B[0:i] increasing if we swap A[i] and B[i]
	// fixRecord[i] : min swaps to make A[0:i] and B[0:i] increasing if we do not swap A[i] and B[i]
	size_t swapRecord = 0, fixRecord = 0;
	if (a.size() != b.size())
		return -1;
	if (a.size() == 1)
		return 0;
	vector<long> A, B;
	A.push_back(a[0]);
	B.push_back(b[0]);
	for (size_t i = 1; i < a.size(); i++)
	{
		if (a[i - 1] >= b[i] || b[i - 1] >= a[i])
			// In this case, the ith manipulation should be same as the i-1th manipulation
			swapRecord++;
		else if (a[i - 1] >= a[i] || b[i - 1] >= b[i])
		{
			// In this case, the ith manipulation should be the opposite of the i-1th manipulation
			size_t temp = swapRecord;
			swapRecord = fixRecord + 1;
			fixRecord = temp;
			isSwap = !isSwap; // Because "opposite"
		}
		else
		{
			// Either swap or fix is OK. Let's keep the minimum one
			isSwap = swapRecord > fixRecord;
			size_t minimum = min(swapRecord, fixRecord);
			swapRecord = minimum + 1;
			fixRecord = minimum;
		}
		A.push_back(isSwap ? b[i] : a[i]);
		B.push_back(isSwap ? a[i] : b[i]);
		outOfSequence |= A[i] <= A[i - 1] || B[i] <= B[i - 1];
	}
	return outOfSequence ? -1 : min(swapRecord, fixRecord);
}
/*
   https://leetcode.com/problems/longest-increasing-subsequence/
   https://www.hackerrank.com/challenges/longest-increasing-subsequent/problem
   100%
   https://www.geeksforgeeks.org/longest-monotonically-increasing-subsequence-size-n-log-n/
1. If A[i] is smallest among all end candidates of active lists, we will start
   new active list of length 1.
2. If A[i] is largest among all end candidates of active lists, we will clone the largest active
   list, and extend it by A[i].
3. If A[i] is in between, we will find a list with largest end element that is smaller than A[i].
   Clone and extend this list by A[i]. We will discard all other lists of same length as this modified list.
[1 2 5 3]
[1]
[1 2] <- Rule (2)
[1 2 5] <- Rule (2)
[1 2 3] <- Rule (3) Discard [1 2 5]

[1 2 5 6 3 4]
[1]
[1 2] 		<- Rule (2)
[1 2 5 6]	<- Rule (2)
[1 2 3]		<- Rule (3)
[1 2 3 4]   <- Rule (2)

[1 2 3 6]   <- Rule (3) Discard [1 2 5 6]
[1 2 3 4] 	<- Rule (3) Discard [1 2 5 6]

3, 2, 4, 1, 5
[3]
[2]
[2 4] or [3 4] => [2 4 5] or [3 4 5]
[1]
[1 4]
[1 4 5]

0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15 => 0 2 6 9 13 15
[0]
[0 8]
[0 4]
[0 4 12]
[0 2 12]
[0 2 10]
[0 2 6]
[0 2 6 14]
[0 1 6 14]
[0 1 6 9]
[0 1 5 9]
[0 1 5 9 13]
[0 1 3 9 13]
[0 1 3 9 11]
[0 1 3 7 11]
[0 1 3 7 11 15]
*/
size_t LongestIncreasingSubsequenceNlogN(vector<size_t> const& data)
{
	vector<size_t> tails; // Note: This records the tails of the subsequences. Not the actual longest increasing subsequence!
	if (!data.empty())
	{
		tails.push_back(data[0]);
		for (vector<size_t>::const_iterator it = data.begin(); it != data.end(); it++)
		{
			vector<size_t>::iterator it1 = lower_bound(tails.begin(), tails.end(), *it); // Look for element >= data[i]
			if (it1 != tails.end())														 // *it1 >= data[i]
				*it1 = *it;																 // *it1 = data[i]
			else
				tails.push_back(*it);
		}
	}
	return tails.size();
}
size_t LongestNonDecreasingSubsequenceNlogN(vector<size_t> const& data)
{
	vector<size_t> tails; // Note: This records the tails of the subsequences. Not the actual longest increasing subsequence!
	if (!data.empty())
		for (vector<size_t>::const_iterator it = data.begin(); it != data.end(); it++)
		{
			vector<size_t>::iterator it1 = lower_bound(tails.begin(), tails.end(), *it); // Look for element >= data[i]
			if (it1 != tails.end())														 // *it1 >= data[i]
			{
				if (*it1 == *it) // *it1 == data[i]
					tails.insert(it1, *it);
				else			// *it1 > data[i]
					*it1 = *it; // *it1 = data[i]
			}
			else
				tails.push_back(*it);
		}
	return tails.size();
}
/*
* https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
* 100%
1,2,3,1,2
1 2 3 1 2 left
3 2 1 2 1 right
3 3 4 4 4 result

2 2 2 2 2
1 2 3 4 5 left
5 4 3 2 1 right
5 5 5 5 5 result

1,2,3,3 2
1 2 3 4 1 left
4 3 2 1 1 right
4 4 4 4 5 result

7 1 -8
1 1 1 left
1 1 1 right
2 2 2 result

0 4 2 0 2
1 2 1 1 2 left
1 3 2 1 1 right
4 4 4 4 4 result

1 -1
1 1 left
1 1 right
2 2 result

1,5,-10,5
1 2  1  2 left
1 2  1  1 right
3 3  4  4 result
*/
size_t LongestNonDecreasingSubsequenceOneReplacement(vector<long> const& data)
{
	if (data.empty())
		return 0;
	else if (data.size() == 1)
		return 1;
	vector<size_t> left(data.size(), 1), right(data.size(), 1);
	for (size_t i = 1; i < data.size(); i++)
		if (data[i] >= data[i - 1])
			left[i] = left[i - 1] + 1;
	for (int i = data.size() - 2; i >= 0; i--)
		if (data[i] <= data[i + 1])
			right[i] = right[i + 1] + 1;
	size_t result = 0;
	for (size_t i = 0; i < data.size(); i++)
	{
		// +1 because of the single-correction.
		if (!i)
			result = right[i + 1] + 1;
		else if (i == data.size() - 1)
			result = max(result, left[i - 1] + 1);
		else if (data[i - 1] <= data[i + 1])
			result = max(result, left[i - 1] + right[i + 1] + 1);
		else
			result = max(result, max(left[i - 1], right[i + 1]) + 1);
	}
	return result;
}

/*
[1 2 5 3]
[1]
[2]
[5]
[5 3]

[1 2 5 6 3 4]
[1]
[2]
[5]
[6]
[6 3]
[6 4]

3, 2, 4, 1, 5 => 3 2 1
[3]
[3 2]
[4 2]
[4 2 1]
[5 2 1]

0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15 => 12 10 9 5 3
[0]
[8]
[8 4]
[12 4]
[12 4 2]
[12 10 2]
[12 10 6]
[14 10 6]
[14 10 6 1]
[14 10 9 1]
[14 10 9 5]
[14 13 9 5]
[14 13 9 5 3]
[14 13 11 5 3]
[14 13 11 7 3]
[15 13 11 7 3]
*/
size_t LongestDecreasingSubsequenceNlogN(vector<size_t>& data)
{
	vector<size_t> tails; // Note: This records the tails of the subsequences. Not the actual longest decreasing subsequence!
	if (!data.empty())
	{
		tails.push_back(data[0]);
		for (vector<size_t>::const_iterator it = data.begin(); it != data.end(); it++)
		{
			vector<size_t>::iterator it1 = ranges::find_if(tails, [it](const auto& value)
				{ return value <= *it; }); // Look for element <= data[i]
			if (it1 != tails.end())													  // *it1 <= data[i]
				*it1 = *it;
			else
				tails.push_back(*it);
		}
	}
	return tails.size();
}
/*
 * https://leetcode.com/problems/russian-doll-envelopes
 * Strategy: Sort the dolls with element-0 ascending, then element-1 descending. Then only use element-1 to construct the longest increasing subsequence.
 * 100%
[2 3]
[5 4]
[6 7]
[6 4]
Result: 3 tails: [3 4 7]

[3,4]
[12,15]
[12,2]
[30,50]
Result: 3 tais: [2 15 50]
 */
size_t LargestRussianDollStack(vector<vector<size_t>>& envelopes)
{
	vector<size_t> tails; // Note: This records the tails of the subsequences. Not the actual longest increasing subsequence!
	if (!envelopes.empty())
	{
		ranges::sort(envelopes, [](vector<size_t> a, vector<size_t> b) -> bool
			{
				return (a[0] < b[0]) || (a[0] == b[0] && a[1] >= b[1]); // Sort the first element ascending. Tie breaker with the second element descending.
			});
		tails.push_back(envelopes[0][1]);
		for (vector<vector<size_t>>::const_iterator it = envelopes.begin(); it != envelopes.end(); it++)
		{
			vector<size_t>::iterator it1 = lower_bound(tails.begin(), tails.end(), (*it)[1]); // Ignore width. Only use the height now. Look for element >= envelopes[i][1]
			if (it1 != tails.end())
				*it1 = (*it)[1]; // This will overwrite the first-element tie-breaker with a smaller value of the second element since it was sorted with descending order.
			else
				tails.push_back((*it)[1]);
		}
	}
	return tails.size();
}
bool IncreasingTriplet(vector<size_t>& data)
{
	vector<size_t> tails;
	if (!data.empty())
		for (vector<size_t>::iterator it = data.begin(); it != data.end(); it++)
		{
			vector<size_t>::iterator it1 = lower_bound(tails.begin(), tails.end(), *it); // Look for element >= data[i]
			if (it1 != tails.end())														 // *it1 >= data[i]
				*it1 = *it;																 // *it1 = data[i]
			else
				tails.push_back(*it);
		}
	return tails.size() >= 3;
}
// https://stackoverflow.com/questions/6877249/find-the-number-of-occurrences-of-a-subsequence-in-a-string
size_t FindSubsequenceRecursive(string const& str, string const& tomatch)
{
	size_t result = 0;
	if (tomatch.empty())
		return 1;
	else if (str.empty())
		return 0;
	if (str[0] == tomatch[0])
		result += FindSubsequenceRecursive(str.substr(1), tomatch.substr(1)) + FindSubsequenceRecursive(str.substr(1), tomatch);
	else
		result += FindSubsequenceRecursive(str.substr(1), tomatch);
	return result;
}
void cpluplus17()
{
	map<int, string> mymap;
	// Structured bindings
	// Return compound objects
	auto [it, success] = mymap.emplace(1, "Hello World!!!");
	assert(success);
	assert(it->first == 1);
	assert(it->second == "Hello World!!!");
	// Compound object iterations
	for (const auto& [key, value] : mymap)
		cout << key << ": " << value << endl;
	// Direct Initialization
	for (auto [i, ch] = pair(0U, ' '); i < 10; i++, ch++)
		cout << "[" << i << ": '" << ch << "'] ";
	cout << endl;
}
long MaxProductOfThree(vector<long>& data)
{
	ranges::sort(data);
	long tmp1 = data[0] * data[1];
	long tmp2 = data[data.size() - 2] * data[data.size() - 3];
	if (data.back() > 0)
		return data.back() * (tmp1 > tmp2 ? tmp1 : tmp2);
	else
		return data.back() * (tmp1 < tmp2 ? tmp1 : tmp2);
}
/*
 * 1 2 3 4 5, n = 2
 * 5 4 3 2 1, reverse the whole vector
 * 4 5 3 2 1, reverse [0,n-1]
 * 4 5 1 2 3, reverse [n,data.size()-1]
 *
 * https://leetcode.com/problems/rotate-array/
 * https://www.hackerrank.com/challenges/circular-array-rotation/problem
 * 100%
 */
void RotateRightArray(vector<int>& data, int n)
{
	n %= data.size();
	reverse(data.begin(), data.end());
	reverse(data.begin(), data.begin() + n);
	reverse(data.begin() + n, data.end());
}
/*
 * https://www.hackerrank.com/challenges/ctci-array-left-rotation/problem?
 * 100%
 * 1 2 3 4 5, n = 2
 * 3 4 5 1 2
 */
vector<int> RotateLeftArray(vector<int>& a, int d)
{
	vector<int> result;
	for (size_t i = 0; i < a.size(); i++)
		result.push_back(a[(i + d) % a.size()]);
	return result;
}

/*
 * https://app.codility.com/programmers/lessons/5-prefix_sums/count_div/
 * Pending. Only 87%
 */
size_t CountDiv(size_t a, size_t b, size_t k)
{
	if (b < a || k > b)
		return 0;
	else if (b == a)
		return !(a % k) ? 1 : 0;
	else if (k == 1)
		return b - a + 1;
	else if (!a && k == b)
		return 2;
	else
	{
		// size_t multiples = (b - a + 1) / k;
		//  n * k >= a => n >= a / k
		// size_t first = round(a / k);
		// size_t last = first + k * multiples;
		// return (last + multiples <= b) ? multiples++ : multiples;
		double result = ((double)b - (double)a + (double)1) / (double)k;
		return !(k % 10) ? floor(result) : round(result);
	}
}
/*
 * https://app.codility.com/programmers/lessons/12-euclidean_algorithm/chocolates_by_numbers/
 * Correctness: 100%
 * 87% due to timeout. For example: ChocolatesByNumbers(415633212, 234332);
 */
long ChocolatesByNumbers(long n, long m)
{
	long count = 0;
	if (n <= 0 || m <= 0)
		return 0;
	else if (n == 1 && m > n)
		return 1;
	else if (m == 1)
		return n;
	else if (m == 2)
		return n / 2;
	long greatestCommonDivisor = gcd(n, m);
	long N = n / greatestCommonDivisor;
	long M = m / greatestCommonDivisor;
	for (long i = 0; i < N;)
	{
		count++;
		i += M;
		i %= N;
		if (!i)
			break;
	}
	return count;
}
/*
 * https://www.hackerrank.com/challenges/frequency-queries/problem
 * 5/15 failed
 * Test case 5 data included in solution as queryFrequencyInput.txt
 */
vector<int> freqQuery(vector<vector<int>>& queries)
{
	unordered_map<int, int> frequency;	 // frequency of data
	unordered_map<int, int> frequencies; // frequeny of frequency
	vector<int> result;
	for (size_t i = 0; i < queries.size(); i++)
	{
		switch (queries[i][0])
		{
		case 1: // Insert
		{
			frequency[queries[i][1]]++;
			frequencies[frequency[queries[i][1]]]++;
		}
		break;
		case 2: // Remove
			if (frequency.count(queries[i][1]))
			{
				if (--frequencies[frequency[queries[i][1]]] <= 0)
					frequencies.erase(frequency[queries[i][1]]);
				frequency[queries[i][1]]--;
			}
			break;
		case 3: // Find frequency
		{
			int j = frequencies.count(queries[i][1]) ? 1 : 0;
			result.push_back(frequencies.count(queries[i][1]) ? 1 : 0);
		}
		break;
		default:
			break;
		}
	}
	return result;
}
/*
 * https://www.hackerrank.com/challenges/encryption/problem
 * 100%
 */
string encryption(string& s)
{
	vector<vector<char>> result;
	s.erase(remove_if(s.begin(), s.end(), ::isspace), s.end());
	size_t row = floor(sqrt(s.size()));
	size_t col = ceil(sqrt(s.size()));
	for (; col * row < s.size();)
		if (row < col)
			row++;
		else
			col++;
	for (size_t i = 0; i < row; i++)
	{
		string str = s.substr(i * col, col);
		vector<char> chars(str.begin(), str.end());
		for (size_t j = str.size(); j < (size_t)col; j++)
			chars.push_back('\0');
		result.push_back(chars);
	}
	ostringstream oss;
	for (size_t i = 0; i < col; i++)
	{
		for (size_t j = 0; j < row && result[j][i] != '\0'; j++)
			oss << result[j][i];
		if (i < col - 1)
			oss << ' ';
	}
	return oss.str();
}
/*
 * https://www.hackerrank.com/challenges/climbing-the-leaderboard/problem
 * 100%
 */
vector<size_t> ClimbLeaderBoard(vector<long>& scores, vector<long>& alice)
{
	vector<size_t> result;
	ranges::sort(scores);
	auto unique = ranges::unique(scores);
	scores.erase(unique.begin(), unique.end());
	for (size_t i = 0; i < alice.size(); i++)
	{
		vector<long>::iterator it = upper_bound(scores.begin(), scores.end(), alice[i]); // Look for element > alice[i]
		result.push_back(distance(it, scores.end()) + 1);
		scores.insert(it, alice[i]);
	}
	return result;
}
long CalculateMedian(vector<long>& data)
{
	const auto middleItr = data.begin() + data.size() / 2; // +data.size() % 2;
	nth_element(data.begin(), middleItr, data.end());
	if (!(data.size() % 2))
	{
		const auto leftMiddleItr = ranges::max_element(data.begin(), middleItr);
		return (*leftMiddleItr + *middleItr) / 2;
	}
	return *middleItr;
}
string TimeInWords(size_t h, size_t m)
{
	static map<int, string> numbers = {
		{ 1, "one" },
		{ 2, "two" },
		{ 3, "three" },
		{ 4, "four" },
		{ 5, "five" },
		{ 6, "six" },
		{ 7, "seven" },
		{ 8, "eight" },
		{ 9, "nine" },
		{ 10, "ten" },
		{ 11, "eleven" },
		{ 12, "twelve" },
		{ 13, "thirteen" },
		{ 14, "fourteen" },
		{ 15, "fifteen" },
		{ 16, "sixteen" },
		{ 17, "seventeen" },
		{ 18, "eighteen" },
		{ 19, "nineteen" },
		{ 20, "twenty" } };
	ostringstream str, hour;
	if (!m)
	{
		str << numbers[h] << " o' clock";
		return str.str();
	}
	else if (m == 15)
	{
		str << "quarter past " << numbers[h];
		return str.str();
	}
	else if (m == 30)
	{
		str << "half past " << numbers[h];
		return str.str();
	}
	else if (m == 45)
	{
		str << "quarter to " << numbers[h + 1];
		return str.str();
	}
	if (m > 30)
	{
		m -= 30;
		m = 30 - m;
		hour << " to " << numbers[h + 1];
	}
	else
		hour << " past " << numbers[h];
	if (m > 20)
		str << "twenty " << numbers[m % 20] << " minutes";
	else
		str << numbers[m] << (m > 1 ? " minutes" : " minute");
	str << hour.str();
	return str.str();
}
/* https://www.hackerrank.com/challenges/jeanies-route/problem
 * This only works for the requirement N cities and N-1 roads. It will NOT work if there is a circle/loop of nodes!
 * 'roads' will have duplicate routes just with opposite directions due to the Undirected Graph nature. For example, [1,2,3] and [2,1,3] are the same path but opposite direction.
 * 100%
 */
size_t PostmanProblemWithoutLoop(size_t n, set<size_t> const& cities, vector<vector<size_t>> const& roads, bool print)
{
	Graph<size_t, size_t> graph;
	for (vector<vector<size_t>>::const_iterator it = roads.begin(); it != roads.end(); it++)
		graph.AddUndirectedEdge((*it)[0], (*it)[1], (*it)[2]);
	if (print)
	{
		cout << endl;
		cout << "Letters: ";
		ranges::copy(cities, ostream_iterator<size_t>(cout, " "));
		cout << endl;
		for (size_t i = 1; i <= n; i++)
			cout << *graph.GetVertex((long)i);
		cout << "Graph cost: " << graph.TotalCost() << ", diameter: " << graph.Diameter() << endl;
	}
	set<size_t> all_cities;
	size_t i = 1;
	generate_n(inserter(all_cities, all_cities.begin()), n, [&i]()
		{ return i++; });
	set<size_t> remove, removed;
	set_difference(all_cities.begin(), all_cities.end(), cities.begin(), cities.end(), inserter(remove, remove.begin())); // Present in first set but not the second.
	long trimmedCost = graph.Prune(remove, removed);																	  // Prune updates the total cost of the graph
	assert(includes(remove.begin(), remove.end(), removed.begin(), removed.end()));
	if (print)
	{
		cout << "Expected removal: ";
		ranges::copy(remove, ostream_iterator<size_t>(cout, " "));
		cout << endl;
		cout << "After removing [";
		ranges::copy(removed, ostream_iterator<size_t>(cout, " "));
		cout << "] from the tree...trimmed cost: " << trimmedCost << endl;
		for (size_t i = 1; i <= n; i++)
			cout << *graph.GetVertex((long)i);
		cout << "Graph cost: " << graph.TotalCost() << ", diameter: " << graph.Diameter() << endl;
	}
	return graph.TotalCost() - graph.Diameter();
}
/*
 * https://leetcode.com/problems/decode-string/
 * https://stackoverflow.com/questions/79915702/regex-nested-recursive-pattern
 * Needs to use either Boost:regex or PCRE2 library
 */
string DecodeStringRegex(string const& str)
{
	long n;
	string encoded;
	ostringstream oss;
	regex re("(\\d+)(\\[[a-zA-Z]+\\])");
	for (sregex_iterator it = sregex_iterator(str.begin(), str.end(), re);
		it != sregex_iterator();
		it++)
	{
		smatch const& match = *it;
		// cout << "Match: " << match.str() << endl;
		//  for (const auto &sub_match : match)
		//	cout << "  Sub-match: " << sub_match.str() << endl;
		if (match.size() == 3)
		// for (size_t i = 1; i < match.size(); ++i)
		{
			cout << "Match: " << match.str(0) << endl;
			// cout << "  Submatch " << i << ": " << match.str(i) << endl;
			istringstream(match.str(1)) >> n;
			string encoded = match.str(2);
			encoded = encoded.substr(1, encoded.size() - 2);
			for (size_t i = 0; i < n; i++)
				oss << encoded;
		}
	}
	return oss.str();
}
/* https://www.hackerrank.com/challenges/sam-and-substrings/problem
 * 100%
 */
uint64_t substrings(string const& s)
{
	/*
	Example: "6789". Substrings: 6, 7, 8, 9, 67, 78, 89, 678, 789, 6789.
 Frequency in substrings at positions
Digit   Unit    Ten     Hundred     Thousand        Sum
6       1       1       1           1           = 6*1*1111
7       2       2       2                       = 7*2*111
8       3       3                               = 8*3*11
9       4                                       = 9*4*1

7: 7 * 100 * 2 + 7 * 10 * 2 + 7 * 2 = (7 * 2)(100 + 10 + 1) = 7 * 2 * 111
8: 8 * 10 * 3 + 8 * 3 = (8 * 3)(10 + 1) = 8 * 3 * 11

		s[i] * n * 11..1 (s.size() - n + 1 times '1').
	*/
	uint64_t sum = 0;
	uint64_t ones = 1;
	for (int i = s.size() - 1; i >= 0; i--)
	{
		sum += ((uint64_t)s[i] - '0') * ones * (uint64_t)(i + 1ull);
		ones = (ones * 10 + 1) % (uint64_t)(1e9 + 7);
		sum %= (uint64_t)(1e9 + 7);
	}
	return sum;
}
/*
 * https://leetcode.com/problems/integer-to-roman/
 * 100%
 */
string NumberToRoman(size_t num)
{
	string roman;
	// >= 1000
	roman.append(num / 1000, 'M');
	if (num >= 1000)
		num %= 1000;

	// 900 - 1000
	if (num >= 900)
	{
		roman.append("CM");
		num -= 900;
	}

	// 500 - 900
	if (num >= 500)
	{
		roman.append(num / 500, 'D');
		num %= 500;
	}

	// 400 - 499
	if (num >= 400)
	{
		roman.append("CD");
		num -= 400;
	}

	// 100 -
	if (num >= 100)
	{
		roman.append(num / 100, 'C');
		num %= 100;
	}

	// 90 - 99
	if (num >= 90)
	{
		roman.append("XC");
		num -= 90;
	}

	// 50 - 89
	if (num >= 50)
	{
		roman.append(num / 50, 'L');
		num %= 50;
	}

	// 40 - 49
	if (num >= 40)
	{
		roman.append("XL");
		num -= 40;
	}
	roman.append(num / 10, 'X');
	if (num >= 10)
		num %= 10;

	if (num == 9)
	{
		roman.append("IX");
		num -= 9;
	}

	if (num == 4)
	{
		roman.append("IV");
		num -= 4;
	}
	roman.append(num / 5, 'V');
	if (num >= 5)
		num %= 5;

	roman.append(num, 'I');
	return roman;
}
/*
 * https://leetcode.com/problems/roman-to-integer/
 * 100%
 */
size_t RomanToNumber(string const& s)
{
	size_t result = 0;
	for (size_t m = s.find('M'); m != string::npos; m = s.find('M', m + 1))
		result += (m > 0 && s[m - 1] == 'C') ? 900 : 1000;
	for (size_t d = s.find('D'); d != string::npos; d = s.find('D', d + 1))
		result += (d > 0 && s[d - 1] == 'C') ? 400 : 500;
	for (size_t c = s.find('C'); c != string::npos; c = s.find('C', c + 1))
		if (c == s.size() - 1 || (s[c + 1] != 'D' && s[c + 1] != 'M'))
			result += (c > 0 && s[c - 1] == 'X') ? 90 : 100;
	for (size_t l = s.find('L'); l != string::npos; l = s.find('L', l + 1))
		result += (l > 0 && s[l - 1] == 'X') ? 40 : 50;
	for (size_t x = s.find('X'); x != string::npos; x = s.find('X', x + 1))
		if (x == s.size() - 1 || (s[x + 1] != 'L' && s[x + 1] != 'C'))
			result += (x > 0 && s[x - 1] == 'I') ? 9 : 10;
	for (size_t v = s.find('V'); v != string::npos; v = s.find('V', v + 1))
		result += (v > 0 && s[v - 1] == 'I') ? 4 : 5;
	for (size_t i = s.find('I'); i != string::npos; i = s.find('I', i + 1))
		if (i == s.size() - 1 || (s[i + 1] != 'V' && s[i + 1] != 'X'))
			result += 1;
	return result;
}
/*
* Calculate the median of 2 sorted lists of numbers in O(log (m+n))
* https://www.geeksforgeeks.org/median-two-sorted-arrays-different-sizes-ologminn-m/
Objective: a[i+1] >= b[j] && b[j+1] >= a[i]
Example (Even number of elements):
1 3 5 7 9
2 4 6 8 10 => 1 2 3 4 [5 6] 7 8 9 10

a: 5 / 2 = 2 (i:1)
b: (10 + 1) / 2 - 2 = 11 / 2 - 2 = 5 - 2 = 3 (j:2)
left: 5
right: 5

1 3		5 7 9 a[i+1] = a[2] = 5
2 4 6	8 10  b[j] = b[2] = 6  => i++
	 <-5 (Increase i)
	 6-> (Decrease j)
a++: 3 (i++: 2)
b: 11/2 - 3 = 5 - 3 = 2 (j:1)
j: 11 / 2 - 3 = 5 - 3 = 2
1 3 5   7 9    a[i+1] = a[3] = 7; a[i] = a[2] = 5
2 4     6 8 10 b[j] = b[1] = 4; b[j+1] = b[2] = 6

median: average(max(a[i], b[j]) + min(a[i+1], b[j+1])) = average(max(5,4), min(7, 6)) = average(5, 6) = (5+6) / 2 = 5.5
=================================
Example (Odd number of elements):
1 3 5 7 9
2 4 6 8 10 11

a: 5 / 2 = 2 (i:1)
b: (11 + 1) / 2 - 2 = 12 / 2 - 2 = 6 - 2 = 4 (j:3)
left: 6
right: 5
	left: 5
	right: 6

1 3		  5  7  9 a[i+1] = a[2] = 5
2 4 6 8	  10 11   b[j] = b[3] = 8 => i++
		<-5
		8->
a++: 3 (i:2)
b: 12/2 - 3 = 6 - 3 = 3 (j:2)
1 3 5	7 9	    a[i+1] = a[3] = 7; a[i] = a[2] = 5
2 4 6	8 10 11 b[j] = 6; b[j+1] = b[3] = 8
left: 6
right: 5

median: Max element in the LEFT (more counts compared to RIGHT): max(a[i], b[j]) = max(a[2], b[2]) = max(5,6) = 6
*/
double SortedListsMedian(vector<long>& a, vector<long>& b)
{
	double result = 0;
	size_t minIndex = 0, maxIndex = min(a.size(), b.size());
	size_t count = a.size() + b.size();
	long i = 0, j = 0;
	if (a.empty() && b.empty())
		return result;
	else if (a.empty() && !b.empty())
		return b.size() % 2 ? b[b.size() / 2] : ((double)b[(b.size() / 2) - 1] + (double)b[b.size() / 2]) / (double)2;
	else if (!a.empty() && b.empty())
		return a.size() % 2 ? a[a.size() / 2] : ((double)a[(a.size() / 2) - 1] + (double)a[a.size() / 2]) / (double)2;
	for (bool found = false; minIndex <= maxIndex && !found;)
	{
		i = (minIndex + maxIndex) / 2;
		/*
		 * For add number, if no 1 is added, integer division by 2 will result in floor integer value.
		 * If 1 is added, integer division by 2 will result in ceiling integer value.
		 * For even number, adding 1 to the count does not affect integer division by 2 as floor integer value is the result.
		 * This will affect the algorithm to decide which partition to take for the odd number of elements.
		 */
		j = ((count + 1) / 2) - i;
		// If j < 0, adjust the number of elements from a included in the left partition
		if (j < 0)
		{
			maxIndex = i - 1; // Decreases i
			continue;
		}
		/* If i == a.size(), no element from a is included in the right partition
		 * If j == 0, no element from b is included in the left partition
		 */
		if (i < (long)a.size() && j > 0 && b[j - 1] > a[i])
			minIndex = i + 1; // i increases; j decreases
		/* If i == 0, no element from a is included in the left partition
		 * If j == b.size(), no element from b is included in the right partition
		 */
		else if (i > 0 && j < (long)b.size() && a[i - 1] > b[j])
			maxIndex = i - 1; // i decreases; j increases
		else
		{			// Found the desired partitions
			if (!i) // No element from a is incuded in the left partition
				result = b[j - 1];
			else if (!j)
				result = a[i - 1];
			else
				result = max(a[i - 1], b[j - 1]);
			found = true;
		}
	} // for
	if (count % 2) // Odd number of total elements in both the sorted list
		return result;
	else if (i == (long)a.size()) // No element from a is included in the right partition
		return (result + b[j]) / 2;
	else if (j == (long)b.size()) // No element from b is included in the right partition
		return (result + a[i]) / 2;
	return (result + min(a[i], b[j])) / 2;
}
/* https://leetcode.com/problems/h-index/
 * 100%
 */
size_t hIndex(vector<size_t>& citations)
{
	size_t result = 0;
	if (citations.size() == 1)
		return citations[0] > 0 ? 1 : 0;
	ranges::sort(citations);
	size_t previous = 0;
	/*
	 * [1,1] => value: 1, count: 2 => h: 1
	 * [1,2] => value: 1,2; count: 1 => h: 1
	 * [1,1,2] => value: 1, count 2 => h: 1
	 * [1,2,2] => value: 2, count: 2 => h: 2
	 * [3,2,2] => value: 2, count: 2 => h: 2
	 * [3,3,2] => value: 3, count: 2
	 */
	for (vector<size_t>::reverse_iterator it = citations.rbegin(); it != citations.rend(); it++)
		if (*it != previous)
		{
			size_t value = *it;
			size_t count = ranges::count_if(citations, [&value](size_t i)
				{ return i >= value; });
			if (value < count && value > result)
				result = value;
			else if (value >= count && min(count, value) > result)
				result = min(count, value);
			previous = *it;
		}
	return result;
}
/* https://leetcode.com/problems/different-ways-to-add-parentheses/
 * 100%
 */
vector<long> diffWaysToCompute(string input)
{
	vector<long> result;
	for (size_t i = 0; i < input.size(); i++)
		if (input[i] == '+' || input[i] == '-' || input[i] == '*')
		{
			vector<long> left = diffWaysToCompute(input.substr(0, i));
			vector<long> right = diffWaysToCompute(input.substr(i + 1));
			for (vector<long>::iterator it = left.begin(); it != left.end(); it++)
				for (vector<long>::iterator it1 = right.begin(); it1 != right.end(); it1++)
					switch (input[i])
					{
					case '+':
						result.push_back(*it + *it1);
						break;
					case '-':
						result.push_back(*it - *it1);
						break;
					case '*':
						result.push_back(*it * *it1);
						break;
					}
		}
	if (result.empty())
	{
		long i;
		istringstream(input) >> i;
		result.push_back(i);
	}
	return result;
}
/* https://leetcode.com/problems/reconstruct-itinerary/
 * https://en.wikipedia.org/wiki/Eulerian_path
 * 100%
 * { {"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"} }
 * (1) JFK -> ATL
 * (2) ATL -> JFK
 * (3) JFK -> SFO
 * (4) SFO -> ATL
 * (5) ATL -> SFO
 * JFK -> ATL -> JFK -> SFO -> ATL -> SFO
 */
vector<string> FindItinerary(vector<vector<string>>& tickets, string const& start)
{
	map<string, multiset<string>> vertices;
	vector<string> itinerary;
	for (vector<vector<string>>::iterator it = tickets.begin(); it != tickets.end(); it++)
		vertices[it->front()].insert(it->back());
	if (vertices.count(start))
		EulerianPath(start, vertices, itinerary);
	reverse(itinerary.begin(), itinerary.end());
	return itinerary;
}
void EulerianPath(string vertex, map<string, multiset<string>>& vertices, vector<string>& path)
{
	for (; !vertices[vertex].empty();)
	{
		string next = *vertices[vertex].begin();
		vertices[vertex].erase(vertices[vertex].begin());
		EulerianPath(next, vertices, path);
	}
	path.push_back(vertex);
}
/*
 * https://en.wikipedia.org/wiki/Fizz_buzz
 * https://leetcode.com/problems/fizz-buzz/submissions/
 * 100%
 */
vector<string> fizzBuzz(size_t n)
{
	vector<string> result;
	for (size_t i = 1; i <= n; i++)
	{
		ostringstream oss;
		if (!(i % 3))
			oss << "Fizz";
		if (!(i % 5))
			oss << "Buzz";
		string str = oss.str();
		if (str.empty())
			str = to_string(i);
		result.push_back(str);
	}
	return result;
}
/*
https://www.hackerrank.com/challenges/johnland/problem
100%
It's possible for John to reach any city from any other city. <- connected graph.
1 ≤ N ≤ 10⁵ cities
1 ≤ M ≤ 2 × 10⁵ roads
0 ≤ Cᵢ < M, all distinct
a road’s length is 2^Cᵢ <- max c is 2^200000
Ranges:

Quantity						Upper bound																			Bits
One road						2^(M−1) = 2^199999																	200,000
One shortest path				Its roads all have different Cs, so the cost is < 2^0 + 2^1 + … + 2^(M−1) = 2^M − 1	≤ 200,000
Sum over all pairs (the answer)	N(N−1)/2 ≈ 5 × 10⁹ < 2³³ pairs, so < 2^200033										≈ 200,033 (about 60,000 decimal digits)

10^5 * (10^5 - 1) / 2 = (10^10 - 10^5) / 2 = 0.5 * 10^10 - 0.5 * 10^5 = 5 * 10^9 - 5 * 10^4 ~= 5 * 10^9

The intended solution follows from the powers of two. Because 2^c is greater than the sum of all smaller powers, one more expensive road outweighs any number of cheaper ones.
So every shortest path runs along the minimum spanning tree.

(1) Build the MST with Kruskal: sort the roads by C and use union-find. Since the Cs are distinct, the MST is unique.
(2) Removing a tree edge with cost 2^c splits the tree into two parts of sizes s and N − s. The edge is on exactly s·(N − s) shortest paths, so it adds s·(N − s) · 2^c to the answer.
(3) Add each s·(N − s) into a bit array of about M + 32 bits, starting at bit c, and carry. Print the bits from the highest set one down.
This runs in O(M log M) time, and no number is ever wider than 32 bits.
Why 32 is enough for "count":
Every c is below M = edges.size(), so the highest column a count is written to is M − 1.
Every count is s · (N − s) ≤ (N/2)² = 2.5 × 10⁹ < 2³².	(N/2) means cutting of the edge which splits the graph into equal 2 halves.
So the answer = Σ count × 2^c < 2³² × (2⁰ + … + 2^(M−1)) < 2³² × 2^M = 2^(M+32).

A number below 2^(M+32) has its highest set bit at position M + 31 or lower. That’s columns 0 … M + 31, exactly M + 32 of them. The carry loop doesn’t carry out of the last column, so once every column below it is done, the last column holds just 0 or 1 and nothing is lost.

Where it depends on the limits:
N must be below 2¹⁷ = 131,072. (N/2)² < 2³² holds only while N/2 < 2¹⁶. The limit N ≤ 10⁵ satisfies that comfortably. If N could be larger, the counts would need more than 32 bits, and the top bits of the answer would be cut off without any error.
c must be below M. The constraint guarantees this. If an input broke it, bits[c] would be written out of bounds with either margin, so it’s worth a check or an at().

In the sample data, N = 5:
The tree. Kruskal adds the roads from cheapest to most expensive and skips any road that would close a loop. It keeps 4–5 (2⁰ = 1), 3–2 (2¹ = 2), 4–2 (2² = 4) and 2–1 (2³ = 8).
It skips 4–3 (2⁴) and 1–3 (2⁵), because their ends are already connected by cheaper roads:
 1 ─(8)─ 2 ─(2)─ 3
		 │
		(4)
		 │
		 4 ─(1)─ 5

Point 2: How many pairs use each edge?
In a tree there is exactly one path between any two cities. Take one edge and imagine cutting it: the tree falls into two parts. A pair of cities on opposite sides must cross that edge, exactly once. A pair on the same side never uses it.
So the number of pairs that use the edge is (size of one part) × (size of the other part) = s · (N − s).
Edge (cost)	Cutting it gives		s · (N − s)	Pairs that cross it				Adds to the sum
4–5 (1)		{5} and {1, 2, 3, 4}	1 · 4 = 4	5–1, 5–2, 5–3, 5–4				4 · 1 = 4
3–2 (2)		{3} and {1, 2, 4, 5}	1 · 4 = 4	3–1, 3–2, 3–4, 3–5				4 · 2 = 8
4–2 (4)		{4, 5} and {1, 2, 3}	2 · 3 = 6	4–1, 4–2, 4–3, 5–1, 5–2, 5–3	6 · 4 = 24
2–1 (8)		{1} and {2, 3, 4, 5}	1 · 4 = 4	1–2, 1–3, 1–4, 1–5				4 · 8 = 32
																				Total	68 ✓

This turns the question around. Instead of finding all ~5 × 10⁹ paths and adding up their edges, you ask each of the N − 1 edges how many paths go through it.
To get s for every edge in one pass, do a DFS from any root and record each vertex’s subtree size. For the edge from a parent down to a child, s is the child’s subtree size.

Point 3: adding up numbers that are too big to store
The answer is Σ count × 2^c. Each count is small: at most (N/2)² = 2.5 × 10⁹, which fits in a uint32_t. But 2^c can have up to 200,000 bits. The trick is that multiplying by 2^c just shifts the count c places to the left in binary.
So it never multiply but writes each count in binary, starting at bit c, and add the columns as you would by hand, carrying 1s:
 count  c   count in binary, shifted left by c   value
   4    0                 100                       4
   4    1                1000                       8
   6    2               11000                      24
   4    3              100000                      32
					 ─────────
					  1000100                      68  ← the expected output

The count for an edge is s · (N − s): the sizes of the two parts you get by cutting it. Those two sizes always add up to N. Of all pairs of numbers with a fixed sum, the product is largest when the two are equal, here s = N − s = N/2. That gives (N/2) · (N/2) = (N/2)².
The 64 is a safety margin: room for the answer to grow above column M − 1, the highest place a count starts.
Why the answer is longer than M bits. Every C is below M, so counts are only placed in columns 0 … M − 1. But a count isn’t a single bit, and it’s much bigger than 1. The count placed at column M − 1 spills into the columns above it.
In the sample, the count 4 = 100 placed at c = 3 reaches column 5. The answer is 7 bits long even though M = 6. Carries from the columns below can push it one place further.
How far it can spill. Every count fits in 32 bits, so every count is below 2³². Then:

answer = Σ count × 2^c < 2³² × (2⁰ + 2¹ + … + 2^(M−1)) < 2³² × 2^M = 2^(M+32)

So the answer has at most M + 32 bits, columns 0 … M + 32. That is why there are M + 32 columns. The bound uses only “a count fits in a uint32_t”, so it holds whatever N is.
It also keeps the carry loop correct. The loop stops at the last column without carrying out of it. Every column the answer could reach is inside the array, so the last few columns end up 0 and no carry is lost.
With too few columns, the last one would hold a multi-bit leftover and the printed answer would be wrong.
The tighter bound. With N ≤ 10⁵, the largest count is s · (N − s) ≤ 50,000 × 50,000 = 2.5 × 10⁹ < 2³². The same calculation then gives answer < 2^(M+32), so M + 32 columns would be enough.
Allocating 32 extra uint64_ts costs 256 bytes, so M + 64 is simply a round number that doesn’t depend on N’s limit.

In code this is an array of M + 64 uint64_t columns, where bits[c] = count for each tree edge (each c appears only once, because the Cs are distinct). Then you sweep from the lowest column up:
Read from the highest 1 down to column 0, the array is the binary answer. Each column only ever holds one count plus a carry of about the same size, so it never overflows 64 bits.

What a column holds. Before the sweep, bits[c] holds one count, up to (N/2)² = 2.5 × 10⁹. During the sweep, it holds that count plus the carry from the column below:

value at column i = count[i] + carry from column i − 1, where that carry = (value at column i − 1) >> 1

The carry can be about as big as a count itself. If neighbouring columns all held the maximum count K, the carry would settle at about K, because K is the solution of carry = (K + carry) / 2. A column could then hold up to about 2K = 5 × 10⁹.

Which types fit:
Type					Max			Holds 5 × 10⁹?
vector<bool> / uint8_t	1 / 255		no: only enough for the final digits, not for counts or carries
uint32_t				4.29 × 10⁹	no: a count alone fits (2.5 × 10⁹), but count + carry can overflow
uint64_t				1.8 × 10¹⁹	yes, with plenty to spare

Why unsigned: the counts are never negative, and >> and & 1 on unsigned values are exactly “divide by 2” and “lowest bit”. On signed values, >> of a negative number doesn’t mean the same thing.
The product needs 64 bits too. size[v] * (n - size[v]) is up to 2.5 × 10⁹, more than a 32-bit type holds. Here size is uint64_t and n is size_t, so the multiplication is done in 64 bits.

That’s how the program handles a 200,000-bit answer without big-number arithmetic.
*/
string RoadsInHackerland(size_t n, vector<vector<size_t>> const& edges)
{
	vector<size_t> from, to;
	vector<size_t> weights;
	for (vector<vector<size_t>>::const_iterator it = edges.begin(); it != edges.end(); it++)
	{
		from.push_back((*it)[0]);
		to.push_back((*it)[1]);
		weights.push_back((*it)[2]);
	}
	Kruskal<size_t, size_t> kruskal(from, to, weights);
	KruskalResult<size_t, size_t> mst = kruskal.MST();
	/*
	Kruskal only knows about the cities named in the roads. A city with no roads at all is invisible to it. With RoadsInHackerland(3, {{1, 2, 0}}), Kruskal sees {1, 2}, which is one tree, so Connected() is true and nothing is thrown.
	The function then returns "10" as if city 3 didn’t exist. A check that also catches this compares the tree’s size with N:
	*/
	if (!mst.Connected() || mst.edges.size() + 1 != n) // A spanning tree on N cities has exactly N − 1 edges
		throw invalid_argument("The graph is disconnected! Some cities would never be reached in the following steps!");
	/*
	mst.edges gives you the first column, the N − 1 tree edges with their c. To fill in the other columns, you need each edge’s s, the size of the part on one side of the cut.
	Root the tree anywhere, say at city 1. Then for the edge between a city v and its parent, the part on v’s side is v’s subtree, so s = size[v].

	The steps are:
	(1) Build the tree’s adjacency list from mst.edges.
	(2) Walk the tree from the root, recording each city’s parent and the c of the edge up to it. This uses a loop rather than recursion: a chain-shaped tree of 10⁵ cities could overflow the stack.
	(3) Go through the cities in reverse order, so children come before parents, adding up subtree sizes. As each city’s subtree is finished, write its count into the bit array.
	*/
	size_t maxExponent = 0;
	// 1. The tree as an adjacency list: (neighbour, c)
	vector<vector<pair<size_t, size_t>>> tree(n + 1);
	for (Edge<size_t, size_t> const& edge : mst.edges)
	{
		maxExponent = max(maxExponent, edge.weight);
		tree[edge.node1].emplace_back(edge.node2, edge.weight);
		tree[edge.node2].emplace_back(edge.node1, edge.weight);
	}
	// 2. Visit order from city 1: every city comes after its parent
	vector<size_t> order{ 1 }, parent(n + 1, 0), upExponent(n + 1, 0); // upExponent[v]: c of the edge parent[v] - v
	vector<bool> seen(n + 1, false);
	seen[1] = true;
	order.reserve(n);
	for (size_t i = 0; i < order.size(); i++)
		for (auto [v, c] : tree[order[i]])
			if (!seen[v])
			{
				seen[v] = true;
				parent[v] = order[i];
				upExponent[v] = c;
				order.push_back(v);
			}
	size_t maxCount = (n / 2) * (n - n / 2); // the largest s · (N − s)
	/*
	vector<uint64_t> because during the carry sweep each column has to hold more than a single binary digit, and the largest value a column can reach doesn’t fit in 32 bits.
	What a column holds. Before the sweep, bits[c] holds one count, up to (N/2)² = 2.5 × 10⁹. During the sweep, it holds that count plus the carry from the column below:
	value at column i = count[i] + carry from column i − 1, where that carry = (value at column i − 1) >> 1
	The carry can be about as big as a count itself. If neighbouring columns all held the maximum count K, the carry would settle at about K, because K is the solution of carry = (K + carry) / 2. A column could then hold up to about 2K = 5 × 10⁹.

	Which types fit:
	Type	Max	Holds 5 × 10⁹?
	vector<bool> / uint8_t	1 / 255	no: only enough for the final digits, not for counts or carries
	uint32_t	4.29 × 10⁹	no: a count alone fits (2.5 × 10⁹), but count + carry can overflow
	uint64_t	1.8 × 10¹⁹	yes, with plenty to spare

	On the sample, mst.edges is (4, 5, c=0), (3, 2, c=1), (4, 2, c=2), (2, 1, c=3). Rooted at 1, the tree is 1 – 2, with 3 and 4 under 2 and 5 under 4.
	maxExponent = 3
	maxCount = 2 * (5 - 2) = 6
	bits.size() = 3 + 1 + 3 = 7

	answer < 2^bit_width(maxCount) × 2^(maxExponent + 1)
	The + 1 comes from adding up the powers of two for columns 0 … maxExponent.

	Step 1: write the answer as a sum. Each tree edge puts its count in column c, which means it contributes count × 2^c. Every c is at most maxExponent, so:
	answer = Σ count_c × 2^c, over c from 0 to maxExponent

	Step 2: bound each count. bit_width(x) is the number of bits needed to write x, so x is always below 2^bit_width(x). For example, 6 = 110 has 3 bits, and 6 < 2³ = 8. Writing B = bit_width(maxCount), every count is below 2^B. So:
	answer < 2^B × (2⁰ + 2¹ + … + 2^maxExponent)

	Step 3: the sum of the powers is where the + 1 comes from. Adding up the powers of two from 2⁰ to 2^k gives a binary number with k + 1 ones. That’s one below 2^(k + 1):
	2⁰ + 2¹ + 2² + 2³ = 1 + 2 + 4 + 8 = 15 = 1111 (binary) = 16 − 1 = 2⁴ − 1

	Columns 0 … 3 are 4 columns, so the sum is 2⁴ − 1, not 2³ − 1. In general, columns 0 … maxExponent are maxExponent + 1 columns:

	2⁰ + … + 2^maxExponent = 2^(maxExponent + 1) − 1 < 2^(maxExponent + 1)

	Putting it together:
	answer < 2^B × 2^(maxExponent + 1)

	On the sample (B = 3, maxExponent = 3): answer < 8 × 16 = 128 = 2⁷, so it fits in 7 bits, columns 0 … 6. The answer is 68 = 1000100, which is exactly 7 bits.

	The + 1 is the same one that turns a highest index into a size. A column index can go up to maxExponent, so there are maxExponent + 1 columns, and the largest number that fits in them is 2^(maxExponent + 1) − 1.

	Processing children first fills in the table row by row:
	City v (processed)	Edge parent[v] – v	c	size[v] = s				s · (N − s)	bits[c]
	5					4 – 5				0	1						1 · 4 = 4	bits[0] = 4
	4					2 – 4				2	2 (itself + 5)			2 · 3 = 6	bits[2] = 6
	3					2 – 3				1	1						1 · 4 = 4	bits[1] = 4
	2					1 – 2				3	4 (itself + 3, 4, 5)	4 · 1 = 4	bits[3] = 4
																					bits = [4, 4, 6, 4]
	// 3. Children before parents: size[v] is final when v is reached
	*/
	vector<uint64_t> size(n + 1, 1), bits(maxExponent + 1 + bit_width(maxCount), 0); // + 1: room for the carries from below
	for (size_t i = order.size() - 1; i > 0; i--)									 // order[0] is the root: it has no edge above it
	{
		size_t v = order[i];
		size[parent[v]] += size[v];
		bits[upExponent[v]] = size[v] * (n - size[v]); // the edge parent[v] - v: s · (N − s), placed in column c
	}
	// Then the carry loop and printing, as before}
	/*
	bits = [4, 4, 6, 4], answer: 1000100
	0: bits: [0, 110]
	1: bits: [0, 0, 1001]
	2: bits: [0, 0, 1, 1000]
	*/
	for (size_t i = 0; i + 1 < bits.size(); i++)
	{
		bits[i + 1] += bits[i] >> 1; // carry everything above the lowest bit into the next column
		bits[i] &= 1;				 // this column's final binary digit
	}
	ostringstream oss;
	long i = bits.size() - 1;
	for (; i >= 0 && !bits[i]; i--)
		; // SKip leading zeros
	for (; i >= 0; i--)
		oss << format("{:b}", bits[i]);
	return oss.str();
}
/*
 * https://www.cppstories.com/2022/ranges-alg-part-one/
 */
void cpp20readonlyranges()
{
	// 1. all_of, any_of, none_of
	cout << "c++26 ranges all_of, any_of, none_of:" << endl;
	const vector<int> nums = { 1, 2, 3, -4, 5, 6, 7, 8 };
	auto is_positive = [](const auto& v)
		{ return v > 0; };
		// standard version:
	assert(!all_of(nums.begin(), nums.end(), is_positive));
	assert(any_of(nums.begin(), nums.end(), is_positive));
	// ranges version:
	assert(!ranges::all_of(nums, is_positive));
	assert(ranges::any_of(nums, is_positive));

	vector<Node<int>> nodes;
	int n = -5;
	for (size_t i = 0; i < 10; i++, n++)
		nodes.push_back(Node<int>(n));
	auto is_positive_val = [](Node<int>& n)
		{
			return n.Item() > 0;
		};
		// standard version:
	assert(!all_of(nodes.begin(), nodes.end(), is_positive_val));
	assert(any_of(nodes.begin(), nodes.end(), is_positive_val));
	// ranges version:
	assert(!ranges::all_of(nodes, is_positive, &Node<int>::Item));
	assert(ranges::any_of(nodes, is_positive, &Node<int>::Item));

	// 2. for_each
	cout << "c++26 ranges for_each:" << endl;
	auto print = [](const auto& v)
		{ cout << v << ", "; };
		// standard version:
	cout << "std::for_each:" << endl;
	for_each(nodes.begin(), nodes.end(), [](Node<int>& n)
		{ cout << n.Item() << ", "; });
	cout << endl;
	cout << "std::for_each only reversed:" << endl;
	for_each(nodes.rbegin(), nodes.rend(), [](Node<int>& n)
		{ cout << n.Item() << ", "; });
	cout << endl;
	// ranges version:
	cout << "std::ranges::for_each:" << endl;
	ranges::for_each(nodes, [](Node<int>& n)
		{ cout << n.Item() << ", "; });
	cout << endl;
	cout << "std::ranges::for_each reversed:" << endl;
	ranges::for_each(nodes | std::views::reverse,
		print, &Node<int>::Item);
	cout << endl;

	// 3. count_if
	cout << "c++26 count_if:" << endl;
	// standard version:
	assert(5 == count_if(nodes.begin(), nodes.end(), [](Node<int>& n)
		{ return n.Item() >= 0; }));
// ranges version:
	assert(5 == ranges::count_if(nodes, [](Node<int>& n)
		{ return n.Item() >= 0; }));
	assert(1 == ranges::count(nodes, 0, &Node<int>::Item));

	// 4. find_if
	cout << "c++26 find_if:" << endl;
	// standard version:
	vector<Node<int>>::iterator it = find_if(nodes.begin(), nodes.end(), [](Node<int>& n)
		{ return n.Item() >= 0; });
	assert(it != nodes.end());
	assert(!it->Item());

	// ranges version:
	it = ranges::find_if(nodes, [](Node<int>& n)
		{ return n.Item() >= 0; });
	assert(it != nodes.end());
	assert(!it->Item());

	// 5. find_first_of
	cout << "c++26 find_first_of:" << endl;
	vector<Node<int>> invalids;
	invalids.push_back(Node<int>(-3));
	invalids.push_back(Node<int>(3));
	// standard version:
	it = find_first_of(nodes.begin(), nodes.end(), invalids.begin(), invalids.end());
	assert(it != nodes.end());
	assert(distance(nodes.begin(), it) == 2);
	auto it2 = find_first_of(next(it), nodes.end(), invalids.begin(), invalids.end());
	assert(it2 != nodes.end());
	assert(distance(nodes.begin(), it2) == 8);
	// -3, -2, -1, 0, 1, 2, 3
	assert(distance(it, it2) == 6);

	// Ranges version
	// -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5
	vector<int> invalidInts = { -3, 3 };
	it = ranges::find_first_of(nodes, invalidInts, ranges::equal_to{}, &Node<int>::Item);
	assert(it != nodes.end());
	auto pos = distance(nodes.begin(), it);
	assert(pos == 2);
	it2 = ranges::find_first_of(nodes | views::drop(pos + 1), invalidInts, ranges::equal_to{}, &Node<int>::Item);
	assert(it2 != nodes.end());
	assert(distance(nodes.begin(), it2) == 8);
	assert(distance(it, it2) == 6);

	// 6. mismatch
	cout << "c++26 mismatch:" << endl;
	const string firstStr = "Hello Super World";
	const string secondStr = "Hello Amazing World";
	// standard version :
	auto [first, second] = mismatch(firstStr.begin(), firstStr.end(), secondStr.begin());
	{
		assert(distance(firstStr.begin(), first) == 6);
	}
	// ranges version
	auto [i1, i2] = ranges::mismatch(firstStr, secondStr);
	assert(distance(firstStr.begin(), i1) == 6);

	// 7. search
	const string_view needle{ "Super" };
	const string_view needle1{ "SUPER" };
	// standard
	const auto it3 = search(firstStr.begin(), firstStr.end(), boyer_moore_searcher(needle.begin(), needle.end()));
	assert(it3 != firstStr.end());
	assert(distance(firstStr.begin(), it3) == 6);
	// ranges case-sensitive
	auto found = ranges::search(firstStr, needle);
	assert(!found.empty());
	assert(distance(firstStr.begin(), found.begin()) == 6);
	assert(distance(firstStr.begin(), found.end()) == 11);
	// ranges case-insensitive
	found = ranges::search(firstStr, needle1, ranges::equal_to{}, ::toupper, ::toupper);
	assert(!found.empty());
	assert(distance(firstStr.begin(), found.begin()) == 6);
	assert(distance(firstStr.begin(), found.end()) == 11);

	const string sequence = "CTGCCCAGGGTTT";
	const char letter = 'C';
	const size_t count = 3;
	cout << "looking for " << count << " " << letter << "'s in " << quoted(sequence) << endl;
	// standard version:
	auto it4 = search_n(sequence.begin(), sequence.end(), count, letter);
	assert(it4 != sequence.end());
	assert(distance(sequence.begin(), it4) == 3);
	// ranges case-sensitive
	found = ranges::search_n(sequence, count, letter);
	assert(!found.empty());
	assert(distance(sequence.begin(), found.begin()) == 3);
	assert(distance(sequence.begin(), found.end()) == 6);
}
/*
 * https://www.cppstories.com/2022/ranges-alg-part-two/
 */
void cpp20ranges()
{
	vector<Node<int>> nodes;
	int n = -5;
	for (size_t i = 0; i < 10; i++, n++)
		nodes.push_back(Node<int>(n));
	// copy_if
	cout << "c++26 ranges copy_if:" << endl;
	// standard version:
	copy_if(nodes.begin(), nodes.end(), ostream_iterator<Node<int>>(cout, ", "), [](const Node<int>& n)
		{ return n.Item() >= 0; });
	cout << endl;
	// ranges version:
	ranges::copy_if(nodes, ostream_iterator<Node<int>>(cout, ", "), [](const Node<int>& n)
		{ return n.Item() >= 0; });
	cout << endl;

	// fill
	cout << "c++26 ranges fill:" << endl;
	nodes.clear();
	nodes.resize(5);
	// standard version
	fill(nodes.begin(), nodes.end(), -1);
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// ranges version
	nodes.clear();
	nodes.resize(5);
	ranges::fill(nodes, -2);
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// generate
	cout << "c++26 ranges generate:" << endl;
	// standard version
	generate(nodes.begin(), nodes.end(), [n = 1]() mutable
		{ return n++; });
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// ranges version
	ranges::generate(nodes, [n = 1]() mutable
		{ return n++; });
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// transform
	cout << "c++26 ranges transform:" << endl;
	// standard version
	transform(nodes.begin(), nodes.end(), nodes.begin(), [](const Node<int>& n) mutable
		{ return n.Item() * -10; });
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// ranges version
	nodes.clear();
	nodes.resize(5);
	ranges::generate(nodes, [n = 1]() mutable
		{ return n++; });
	ranges::transform(nodes, nodes.begin(), [](const Node<int>& n) mutable
		{ return n.Item() * 10; });
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	vector<Node<int>> nodes1{ 5, Node<int>(10) };
	vector<int> numbers = { -1, 1, 2, -2, 3 };
	assert(nodes1.size() == 5);
	for (vector<Node<int>>::iterator it = nodes1.begin(); it != nodes1.end(); it++)
		assert(it->Item() == 10);
	ranges::transform(nodes1, numbers, nodes1.begin(), [](const Node<int>& n, int number)
		{ return n.Item() * number; });
	ranges::copy(nodes1, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// remove
	cout << "c++26 ranges remove:" << endl;
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
// standard version
	nodes.erase(remove_if(nodes.begin(), nodes.end(), [](const Node<int>& n)
		{ return n.Item() < 0; }),
		nodes.end());
	assert(nodes.size() == 5);
	cout << "vector<Nodes<int>> after std::remove_if: ";
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// ranges version
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
	nodes.erase(ranges::remove_if(nodes, [](const Node<int>& n)
		{ return n.Item() < 0; })
		.begin(),
		nodes.end());
	assert(nodes.size() == 5);
	cout << "vector<Nodes<int>> after ranges::remove_if: ";
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// c++26 version:
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
	erase_if(nodes, [](const Node<int>& n)
		{ return n.Item() < 0; });
	assert(nodes.size() == 5);
	cout << "vector<Nodes<int>> after std::erase_if: ";
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// replace
	cout << "c++26 ranges replace:" << endl;
	// standard version
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
	replace(nodes.begin(), nodes.end(), Node<int>(-1), Node<int>(100));
	// ranges version
	ranges::replace(nodes, 1, Node<int>(200), &Node<int>::Item);
	ranges::replace(nodes, Node<int>(0), Node<int>(1000));
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// reverse
	cout << "c++26 ranges reverse:" << endl;
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
// standard version
	reverse_copy(nodes.begin(), nodes.end(), ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// ranges version
	ranges::reverse_copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// rotate
	cout << "c++26 ranges rotate:" << endl;
	// standard version
	Node<int> firstNode(nodes[0]);
	auto newPos = rotate(nodes.begin(), next(nodes.begin(), 1), nodes.end());
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// -4, -3, -2, -1, 0, 1, 2, 3, 4, -5
	assert(9 == distance(nodes.begin(), newPos));
	cout << firstNode << " is now at position " << distance(nodes.begin(), newPos) << endl;
	// ranges version
	auto zeroPos = ranges::find(nodes, Node<int>(0));
	assert(zeroPos != nodes.end());
	Node<int> firstNode1(nodes[0]);
	assert(-4 == firstNode1.Item());
	auto newPos1 = ranges::rotate(nodes, zeroPos);
	// 0, 1, 2, 3, 4, -5, -4, -3, -2, -1
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	assert(6 == distance(nodes.begin(), newPos1.begin()));
	cout << firstNode1 << " is now at position " << distance(nodes.begin(), newPos1.begin()) << endl;

	// shuffle
	// std::random_shuffle was deprecated and removed in C++17
	cout << "c++26 ranges shuffle:" << endl;
	//  Seed with a real random value, if available
	pcg_extras::seed_seq_from<random_device> seed_source;
	// Make a random number engine
	pcg64 rng(seed_source);
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
	shuffle(nodes.begin(), nodes.end(), rng);
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	nodes.clear();
	nodes.resize(10);
	ranges::generate(nodes, [n = -5]() mutable
		{ return n++; });
	ranges::shuffle(nodes, rng);
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// sample
	cout << "c++26 ranges sample:" << endl;
	vector<Node<int>> firstSample, secondSample;
	sample(nodes.begin(), nodes.end(), back_inserter(firstSample), 5, rng);
	assert(!firstSample.empty());
	ranges::copy(firstSample, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	ranges::sample(firstSample, back_inserter(secondSample), 3, rng);
	assert(!secondSample.empty());
	ranges::copy(secondSample, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;

	// unique
	cout << "c++26 ranges unique:" << endl;
	nodes.clear();
	// 1, 1, 5, 5, 2, 2, 3, 3, 4, 4, 2, 2, 5, 5
	// 1, 5, 2, 3, 4, 2, 5
	nodes.push_back(Node<int>(1));
	nodes.push_back(Node<int>(1));
	nodes.push_back(Node<int>(5));
	nodes.push_back(Node<int>(5));
	nodes.push_back(Node<int>(2));
	nodes.push_back(Node<int>(2));
	nodes.push_back(Node<int>(3));
	nodes.push_back(Node<int>(3));
	nodes.push_back(Node<int>(4));
	nodes.push_back(Node<int>(4));
	nodes.push_back(Node<int>(2));
	nodes.push_back(Node<int>(2));
	nodes.push_back(Node<int>(5));
	nodes.push_back(Node<int>(5));
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// auto unique = ranges::unique(nodes, {}, &Node<int>::Item);
	auto unique = ranges::unique(nodes);
	// After the first run to unique(), the nodes vector is modified so that elements to be removed are passed to the end of the container. What’s more, they are of unspecified value.
	// The returned object contains a sub-range pointing to the first “removed” element and the end of the input range.
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	// So, use erase to remove those elements from the container
	nodes.erase(unique.begin(), unique.end());
	cout << "After removing duplicate items in the same group: ";
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	ranges::sort(nodes, {}, &Node<int>::Item);
	cout << "After sort: ";
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	unique = ranges::unique(nodes);
	nodes.erase(unique.begin(), unique.end());
	cout << "After removing duplicate items in the same group: ";
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	cout << "After sort: ";
	ranges::sort(nodes, {}, &Node<int>::Item);
	ranges::copy(nodes, ostream_iterator<Node<int>>(cout, ", "));
	cout << endl;
	vector<long> a;
	a.resize(10);
	ranges::generate(a, [n = 1]() mutable
		{ return n++; });
	ranges::transform(a, a, a.begin(), plus{}); // This is binary_transform using 2 vectors. In this case, it uses duplicate vector a.
	cout << "After transform with plus: ";
	ranges::copy(a, ostream_iterator<long>(cout, ", "));
	cout << endl;
}
/*
 * https://www.cppstories.com/2018/06/variant/
 * https://www.cppstories.com/2018/09/visit-variants/
 */
void cpp20variants()
{
	variant<long, float, string> lfs;
	static_assert(variant_size_v<decltype(lfs)> == 3);
	// default initialized to the first alternative, should be 0
	visit(VariantVisitor{}, lfs);
	// index will show the currently used 'type'
	cout << "Currently used type in variant: " << lfs.index() << endl;
	assert(0 == lfs.index());
	lfs = 123.456f;
	cout << "Currently used type in variant: " << lfs.index() << endl;
	assert(1 == lfs.index());
	lfs = "Hello World!!!";
	cout << "Currently used type in variant: " << lfs.index() << endl;
	assert(2 == lfs.index());
	// get_if<>
	if (const auto lPtr(get_if<long>(&lfs)); lPtr)
		cout << "long pointer: " << *lPtr << endl;
	else if (const auto fPtr(get_if<float>(&lfs)); fPtr)
		cout << "float pointer: " << *fPtr << endl;
	if (holds_alternative<long>(lfs))
		cout << "variant lfs holds a long value" << endl;
	else if (holds_alternative<float>(lfs))
		cout << "variant lfs holds a float value" << endl;
	else if (holds_alternative<string>(lfs))
		cout << "variant lfs holds a string value" << endl;
	try
	{
		/* std::get<Type|Index>(variant)
		 * It returns a reference to the desired type if it’s active (You can pass a Type or Index).
		 * If not then you’ll get std::bad_variant_access exception.
		 */
		auto f = get<float>(lfs);
		cout << "It's float! " << f << endl;
	}
	catch (bad_variant_access&)
	{
		cout << "Variant lfs currently does not hold a floating point value!" << endl;
	}
	// visit
	visit(VariantVisitor{}, lfs);
	lfs = 123;
	visit(VariantVisitor{}, lfs);
	lfs = 123.456f;
	visit(VariantVisitor{}, lfs);

	// Compile-time error if first alternative type does NOT have a default constructor
	// variant<Poker, long, float, string> invalid; class Poker does not have  a default constructor
	variant<monostate, Poker, long, float, string> variant1;
	cout << "Currently used type in variant1: " << variant1.index() << endl;

	// Ambiguity: double might convert to float or long.
	// variant<long, float, string> variant2 {123.456};
	// Resolve ambiguity by in_place
	variant<long, float, string> variant2{ in_place_index<1>, 123.456 }; // double!
	cout << "variant active type: " << variant2.index() << ", value: " << get<float>(variant2) << endl;

	variant<long, float, string> variant3{ "Hello" };
	variant3 = 123;						  // long
	variant3.emplace<2>(string("Hello")); // string
	// get returns a reference.
	get<string>(variant3) += string(" World!!!");
	assert("Hello World!!!" == get<string>(variant3));
	variant3 = 123.456f;
	if (auto pFloat = get_if<float>(&variant3); pFloat)
	{
		*pFloat *= 2.0f;
		assert(123.456f * 2.0f == get<float>(variant3));
	}
	variant<long, VariantException> variant4;
	try
	{
		variant4 = VariantException(0);
	}
	catch (...)
	{
		assert(!variant4.valueless_by_exception());
		// variant state is healthy and unchanged
		cout << get<long>(variant4) << endl;
	}
	try
	{
		variant4.emplace<0>(VariantException(10)); // calls "long()" conversion operator
	}
	catch (...)
	{
		assert(!variant4.valueless_by_exception());
		cout << get<long>(variant4) << endl;
	}
	variant<long, float, string> v1{ "Hello World!!!" };
	variant<long, double, string> v2{ 10 };
	variant<long, double, string> v3{ 123.456 };
	variant<long, float, string> v4{ 123.456f };
	visit(VariantVisitor{}, v1, v2, v3, v4);
}
/*
 * https://www.hackerrank.com/challenges/gena/problem
 * 100%
 * vector index # is the size of disk
 * vector element is tower #
 *
 * Use breadth-first search until the final state of 0 (0-based index) is found.
 *
 * Represent each possible arrangement as a binary number of length 2 * discCount.
 * The rightmost 2 digits represent the pole of disc 1, the next two digits represent the position of disk 2, etc.,
 * Then do a bfs of the graph starting at init_state...
 *
 * [2, 3]
 * Towers: 1 2 3 4
 * Discs:    0 1
 *
 * [4 3 2 1]
 * Towers: 1 2 3 4
 * Discs : 4 3 2 1 (3 moves):
 *
 * [1 4 1]
 * Towers: 1      2 3 4
 * Discs : [3, 1]     2 {1: [3, 1], 4: [2]}
 */
vector<uint64_t> BFSNextMoves(uint64_t state, size_t towerCount, size_t discCount)
{
	// Returns a list of states that can be achieved from the given state
	vector<uint64_t> states;
	size_t towerBitCount = (floor(log2(towerCount - 1)) + 1);
	size_t towerBitMask = ~(-(1 << towerBitCount));
	map<size_t, size_t> topDiscs;
	set<size_t> poles, skippedPoles;
	size_t pole;
	// bitset<64> bm(towerBitMask);
	// cout << "towerBitMask: " << bm << endl;
	for (size_t d = 0; d < discCount; d++)
	{
		/* {1, 4, 2, 4, 2, 2}: 01_01_11_01_11_00
		 * Pole Disc
		 * 0	0
		 * 3	[1, 3]
		 * 1	[2, 4, 5]
		 */
		pole = (state >> (d * towerBitCount)) & towerBitMask;
		// cout << "Current state: Pole: " << pole << ", discs: " << d << endl;
		if (!poles.count(pole))
		{
			topDiscs[d] = pole;
			poles.emplace(pole);
		}
	}
	// cout << endl;
	for (map<size_t, size_t>::const_iterator it = topDiscs.begin(); it != topDiscs.end(); it++)
	{
		/*
		 * Next moves:
		 * Disc Poles
		 * 0	[1,2,3]
		 * 1	[1,2]
		 * 2	[2]
		 */
		skippedPoles.emplace(it->second); // (1) Skip it's own pole. (2) Skip poles with smaller discs on top.
		for (size_t p = 0; p < towerCount; p++)
			if (!skippedPoles.count(p))
			{
				size_t offset = towerBitCount * it->first;
				uint64_t s = state & ~(towerBitMask << offset);
				s |= (p << offset);
				bitset<64> bs(s);
				// cout << "Next move: " << bs << " Pole: " << p << ", disc: " << it->first << endl;
				states.push_back(s);
			}
	}
	return states;
}
int ResetTowerOfHanoi(size_t towerCount, vector<size_t> const& poles)
{
	ostringstream oss;
	/*
	4: 00 01 10 11
	3: 00 01 10
	5: 00 01 10 11 100
	2^x = num
	x = log2(num)
	*/
	if (towerCount <= 1)
		return -1;
	size_t towerBitCount = BitCountOfNChoices(towerCount); // floor(log2(towerCount - 1)) + 1;
	size_t towerBitMask = ~(-(1 << towerBitCount));
	size_t discCount = poles.size(), bitCount = towerBitCount * discCount;
	if (bitCount > sizeof(uint64_t) * 8)
	{
		oss << "Too many discs/poles! " << towerCount << " towers " << discCount << " discs needs " << bitCount << " number of bits!";
		throw invalid_argument(oss.str());
	}
	uint64_t state = 0; // 64-bit
	// bitset<64> bm(towerBitMask);
	// cout << "towerBitMask: " << bm << endl;
	/* {1, 4, 2, 4, 2, 2}: 01_01_11_01_11_00
	 * Pole Disc
	 * 0	0
	 * 3	[1, 3]
	 * 1	[2, 4, 5]
	 */
	for (size_t d = 0; d < discCount; d++)
	{
		// cout << "Pole " << poles[d] - 1 << " discs: " << d << endl;
		state |= (poles[d] - 1) << (d * towerBitCount);
	}
	bitset<64> s(state);
	// cout << "state: " << s << endl;
	deque<towerofhanoi_state_t> queue;
	queue.push_back(towerofhanoi_state_t(state, 0));
	set<uint64_t> visited{ state };
	for (; !queue.empty();)
	{
		towerofhanoi_state_t s = queue.front();
		queue.pop_front();
		if (!s.state)
			return s.moves;
		else
		{
			vector<uint64_t> states = BFSNextMoves(s.state, towerCount, discCount);
			for (vector<uint64_t>::const_iterator it = states.begin(); it != states.end(); it++)
			{
				if (!visited.count(*it))
				{
					queue.push_back(towerofhanoi_state_t(*it, s.moves + 1));
					visited.emplace(*it);
				}
			}
		}
	}
	return -1; // Impossible to reset the towers of discs
}
/*
 * https://en.wikipedia.org/wiki/Kaprekar_number
 * https://www.hackerrank.com/challenges/kaprekar-numbers/problem
 * 100%
 */
vector<long> KaprekarNumbers(long p, long q)
{
	string d, str, r, l;
	long j, k;
	int64_t square;
	vector<long> result;
	for (long i = p; i <= q; i++)
		try
		{
			d = to_string(i);
			square = (int64_t)i * (int64_t)i;
			str = to_string((int64_t)i * (int64_t)i);		 // Overflows for 32-bit system when i > 65535
			r = str.substr(str.size() - d.size(), d.size()); // str: 1234, d: 12 => r: 34
			l = str.substr(0, str.size() - r.size());		 // l: 12
			j = 0;
			k = 0;
			istringstream(l) >> j;
			istringstream(r) >> k;
			if (j + k == i)
				result.push_back(i);
		}
		catch (exception& e)
		{
			cout << e.what() << '\n';
		}
		return result;
}
/*
 * ....
 * ..x.
 * ..x.
 * x...
 *
* 	0	1	2	3
0	.	.	.	.
1	.	.	x	.
2	.	.	x	.
3	x	.	.	.

	0	1	2	3
0	1   2   3   4
1	5   6   x   6
2	7   8   x   8
3	x   8   9  10

 * ..x.
 * ....
 * ....
 * x...

* 	0	1	2	3
0	.	.	x	.
1	.	.	.	.
2	.	.	.	.
3	x	.	.	.

* 	0	1	2	3
0	1   2   x   0
1	1   2   3   4
2	5   6   7   8
3	x   0   1   2

 * ....
 * ..x.
 * ....
 * x...
 *
* 	0	1	2	3
0	.	.	.	.
1	.	.	x	.
2	.	.	.	.
3	x	.	.	.

* 	0	1	2	3
0	1	2	3	4
1	5	6	x	6
2	7	8	8	9
3	x	9	9	10

*/
size_t MatrixPerimeter(vector<vector<size_t>>& area, vector<string>& grid)
{
	if (grid.empty() || area.empty() || area.size() < 2 || area[0].size() < 2)
		return 0;
	long r1 = area[0][0], c1 = area[0][1], r2 = area[1][0], c2 = area[1][1];
	if (r1 < 0 || c1 < 0 || r2 < 0 || c2 < 0 || r2 < r1 || c2 < c1 || r2 >= grid.size() || c2 >= grid[0].size())
		return 0;
	size_t width = c2 - c1 + 1;
	string str1 = grid[r1].substr(c1, width);
	string str2 = grid[r2].substr(c1, width);
	if (str1.find("x") != string::npos || str2.find("x") != string::npos)
		return 0;
	size_t perimeter = 2 * width;
	size_t y = r1 + 1;
	for (; y < r2; y++)
	{
		if (grid[y][c1] == 'x')
			return 0;
	}
	if (y == r2 && (y - (r1 + 1)) > 0)
		perimeter += r2 - (r1 + 1);
	y = r1 + 1;
	for (; y < r2; y++)
	{
		if (grid[y][c2] == 'x')
			return 0;
	}
	if (y == r2 && (y - (r1 + 1)) > 0)
		perimeter += r2 - (r1 + 1);
	return perimeter;
}
/*
 * https://www.hackerrank.com/challenges/the-power-sum/problem
 * sum = x^power
 * logx(sum)  = power
 * x = pow(sum, 1.0/power)
 * 100%
 */
size_t PowerSum(size_t sum, size_t power, size_t i)
{
	size_t n = pow(i, power);
	if (n > sum)
		return 0;
	else if (n == sum)
		return 1;
	return PowerSum(sum, power, i + 1) + PowerSum(sum - n, power, i + 1);
}
/*
 * https://www.hackerrank.com/challenges/journey-to-the-moon/problem
 * 100%
 * [0,1,4] [2,3] [5]
 * [0,2] [0,3]
 * [1,2] [1,3]
 * [4,2] [4,3]
 * [0,5]
 * [1,5]
 * [4,5]
 * [2,5]
 * [3,5]
 * Total: 11 pairs (3*2 + 3*1 + 2*1 = 6 + 3 + 2 = 11)
 * Sizes:
 * {1: 1} {2: 1} {3:1} => (1) * (2*1) + (1) * (3*1) + (2*1) * (3*1) = 2 + 3 + 6 = 11
 *
 * [0, 1] [2, 3] n:4
 * [0, 2] [0,3]
 * [1, 2] [1,3]
 * Total: 4 pairs
 * Sizes:
 * {2: 2} 2 * 2 => 2 * (2*2 - 2)
 *
 * [0, 1] [2, 3] [4, 5] n:6
 * [0, 2] [0,3] [0,4] [0,5]
 * [1, 2] [1,3] [1,4] [1,5]
 * [2,4] [2,5]
 * [3,4] [3,5]
 * Total: 12 pairs
 * Sizes:
 * {2: 3} 2 * 4 + 2 * 2 = 12 => 2 * (2*3 - 2) + 2 * (2*3 - 2 - 2)
 *
 * [0, 1] [2, 3] [4, 5] [6,7] n:8
 * [0, 2] [0,3] [0,4] [0,5] [0,6] [0,7]
 * [1, 2] [1,3] [1,4] [1,5] [1,6] [1,7]
 * [2,4] [2,5] [2,6] [2,7]
 * [3,4] [3,5] [3,6] [3,7]
 * [4,6] [4,7]
 * [5,6] [5,7]
 * Total: 24 pairs
 * Sizes:
 * {2: 4} 2 * 6 + 2 * 4 + 2 * 2 = 12 + 8 + 4 = 24 => 2 * (2*4 - 2) + 2 * (2*4 - 2 - 2) + 2 * (2*4 - 2 - 2 - 2)
 *
 * [0, 1, 2] [3, 4, 5] n:6
 * [0, 3] [0,4] [0,5]
 * [1, 3] [1,4] [1,5]
 * [2, 3] [2,4] [2,5]
 * Total: 9 pairs
 * Sizes:
 * {3: 2} 3 * 3 = 9 => 3 * (3*2 - 3)
 *
 * [0, 1, 2] [3, 4, 5] [6,7,8] n:9
 * [0, 3] [0,4] [0,5] [0,6] [0,7] [0,8]
 * [1, 3] [1,4] [1,5] [1,6] [1,7] [1,8]
 * [2, 3] [2,4] [2,5] [2,6] [2,7] [2,8]
 * [3,6] [3,7] [3,8]
 * [4,6] [4,7] [4,8]
 * [5,6] [5,7] [5,8]
 * Total: 18 + 9 = 27 pairs
 * Sizes:
 * {3: 3} 3 * 6 + 3 * 3 = 18 + 9 = 27 => 3 * (3*3 - 3) + 3  (3*3 - 3 - 3)
 *
 * [0, 1, 2] [3, 4, 5] [6,7,8] [9,10,11] n:12
 * [0, 3] [0,4] [0,5] [0,6] [0,7] [0,8] [0,9] [0,10] [0,11]
 * [1, 3] [1,4] [1,5] [1,6] [1,7] [1,8] ...
 * [2, 3] [2,4] [2,5] [2,6] [2,7] [2,8] ...
 * [3,6] [3,7] [3,8] [0,9] [0,10] [0,11]
 * [4,6] [4,7] [4,8] ...
 * [5,6] [5,7] [5,8] ...
 * [6,9] [6,10] [6,11]
 * [7,9] [7,10] [7,11]
 * [8,9] [8,10] [8,11]
 * Total: 3 * 9 + 3 * 6 + 3 * 3 = 27 + 18 + 9 = 54 => 3 * (3*4 - 3) + 3 * (3*4 - 3 - 3) + 3 * (3*4 - 3 - 3 - 3)
 * Sizes:
 * {3: 4}
 *
 * [1, 2] [2, 3] n:4 => [0] [1,2,3]
 * [0, 1] [0, 2] [0,3]
 * Total: 3 pairs: 1 * 3
 * Sizes:
 * {1: 1} {3:1} => (3*1) *(1*1) = 3
 *
 * [1, 2] [2, 3] n:10 => [0] [4] [5] [6] [7] [8] [9] [1,2,3]
 * [0, 1] [0, 2] [0,3]
 * [4, 1] [4, 2] [4,3]
 * [5, 1] [5, 2] [5,3]
 * [6, 1] [6, 2] [6,3]
 * [7, 1] [7, 2] [7,3]
 * [8, 1] [8, 2] [8,3]
 * [9, 1] [9, 2] [9,3]
 * Total: 7*3 + BinomialCoefficient(7,2) = 21 + 21 = 42
 * Sizes:
 * {1: 1} {3:1} => (3*1) *(1*1) = 3
 *
 * {0, 1}, {2, 3}, {0, 4} => [0, 1, 4] [2,3]
 * [0,2] [0,3]
 * [1,2] [1,3]
 * [4,2] [4.3]
 * Total: 6 pairs (2 * 3 = 6)
 * Sizes:
 * {2: 1} {3:1} => (3*1*2) = 6
 *
 * {0, 2} n:4 => [0,2] [1] [3]
 * [1,0] [1,2]
 * [3,0] [3,2]
 * [1,3]
 * Total: 4 (1*2 + 1*2 + BinomialCoefficient(2,2) = 5)
 * Sizes:
 * {1:2} {2:1} => (1*2)*(2*1) = 4
 *
 * {0, 2} n:10 => [0,2] [1] [3] [4] [5] [6] [7] [8] [9]
 * [1,0] [1,2]
 * [3,0] [3,2]
 * [4,0] [4,2]
 * [5,0] [5,2]
 * [6,0] [6,2]
 * [7,0] [7,2]
 * [8,0] [8,2]
 * [9,0] [9,2]
 * [1,3]
 * Total: 4 (8*2 + BinomialCoefficient(8,2) = 16 + 28 = 44)
 * Sizes:
 * {1:8} {2:1} => (1*2)*(8*1) + BinomialCoefficient(8,2) = 16 + 28 = 44
 *
 * {1,2} {3,4} n:10 => [0] [5] [6] [7] [8] [9] [1,2] [3,4]
 * Total: 6*2 + 6 * 2 + BinomialCoefficient(6,2) + 2^2 = 12 + 12 + 15 + 4 = 43
 * Sizes:
 * {1: 6} {2:2} => 6 * 4 + BinomialCoefficient(6,2) + 2^2 = 24 + 15 + 4 = 43
 *
 * {0, 2} n:5 => [0,2] [1] [3] [4]
 * [1,0] [1,2]
 * [3,0] [3,2]
 * [4,0] [4,2]
 * [1,3] [1,4] [3,4]
 * Total: 9 (1*2 + 1*2 + 1*2 + BinomialCoefficient(3,2) = 9)
 * Sizes:
 * {1:3} {2:1} => (1*3)*(2*1) + BinomialCoefficient(3,2) = 6 + 3 = 9
 */
uint64_t DistinctPairs(size_t n, vector<vector<long>> const& astronauts)
{
	vector<long> data(n);
	ranges::generate(data, [n = 0]() mutable
		{ return n++; });
	DisJointSet<long> disjointSet(data);
	for (vector<vector<long>>::const_iterator it = astronauts.begin(); it != astronauts.end(); it++)
		disjointSet.Union((*it)[0], (*it)[1]);
	// disjointSet.Print(data);
	map<long, vector<long>> sets;
	disjointSet.GetSets(data, sets);
	uint64_t sum = 0;
	map<size_t, size_t> sizes; /* Key: items # in groups, Value: Count of such groups */
	for (map<long, vector<long>>::const_iterator it = sets.begin(); it != sets.end(); it++)
		sizes[it->second.size()]++;
	for (map<size_t, size_t>::const_iterator it = sizes.begin(); it != sizes.end(); it++)
	{
		uint64_t s1;
		s1 = it->first * it->second;
		if (it->second > 1)
		{
			if (it->first == 1)
				sum += BinomialCoefficients<uint64_t>(it->second, 2);
			else
			{
				for (uint64_t i = s1 - it->first; i > 0; i -= it->first)
					sum += it->first * i;
			}
		}
		for (map<size_t, size_t>::const_iterator it1 = next(it, 1); it1 != sizes.end(); it1++)
			sum += s1 * it1->first * it1->second;
	}
	return sum;
}
/* https://www.hackerrank.com/challenges/torque-and-development/problem
 * 100%
 */
size_t RoadsAndLibraries(size_t n, size_t c_lib, size_t c_road, vector<vector<size_t>> const& cities)
{
	vector<long> data(n);
	ranges::generate(data, [n = 1]() mutable
		{ return n++; });
	DisJointSet<long> disjointSet(data);
	for (vector<vector<size_t>>::const_iterator it = cities.begin(); it != cities.end(); it++)
		disjointSet.Union((*it)[0], (*it)[1]);
	// disjointSet.Print(data);
	map<long, vector<long>> sets;
	disjointSet.GetSets(data, sets);
	size_t cityCount = 0, result = 0;
	for (map<long, vector<long>>::iterator it = sets.begin(); it != sets.end(); it++)
	{
		cityCount += it->second.size();
		result += min((it->second.size() - 1) * c_road + c_lib, c_lib * it->second.size());
	}
	return result + (n - cityCount) * c_lib;
}
/* https://www.hackerrank.com/challenges/recursive-digit-sum/problem
 * 100%
 */
char SuperDigit(string const& n, size_t k)
{
	bool hasNine = false;
	size_t sum = 0;
	for (string::const_iterator it = n.begin(); it != n.end(); it++)
	{
		if (*it != '9')
			sum += *it - '0';
		else
			hasNine = true;
		if (sum > 9)
			sum = sum / 10 + sum % 10;
	}
	if (!sum && hasNine)
		sum = 9;
	if (k % 10)
	{
		sum *= k;
		if (sum > 9)
		{
			size_t sum1 = sum / 10;
			sum = sum % 10;
			for (; sum1 > 0; sum1 /= 10)
			{
				sum += sum1 % 10;
				if (sum > 9)
					sum = sum / 10 + sum % 10;
			}
		}
	}
	return sum;
}
/*
 * https://www.hackerrank.com/challenges/subset-component/problem?isFullScreen=true
 * WIP. Bad problem description.
 * Treat 1s in an integer as the edges of a connected component,
	and all 0s as singletons. How many connected components are in
	the powerset of all the integers?
a:[1]
b:0 zeros:1 result:2
b:1 zeros:1 result:4
b:2 zeros:1 result:6
b:3 zeros:1 result:8
result += 1 129
zeroes = [0]
result -= 1 = 128

a:[0, 0, 3, 5] [0,0,0x011,0x101]
b:0 zeros:2 result:4
b:1 zeros:3 result:12
b:2 zeros:3 result:20
b:3 zeros:3 result:28
result += 15 = 508+15=523
zeroes = [0, 0]
result -= 3 = 523-3 = 520

a:[0,5,9] [0, 0x0101, 0x1001]
b:0 zeros:1 result:2
b:1 zeros:3 result:10
b:2 zeros:2 result:14
b:3 zeros:2 result:18
result += 7 = 498 + 7 = 505
zeroes = [0]
result -= 1 = 504
 */
size_t FindConnectedComponents(vector<long>& data)
{
	// Remove singletons (less than 2 set bits)
	ranges::transform(data, data.begin(), [](const long& i) mutable
		{ return Count1Bits(i) < 2 ? 0 : i; });
	size_t result = 0;
	for (size_t i = 0; i < sizeof(long) * 8; i++)
	{
		size_t zeroes = 0; // Number of zeroes at this bit for all numbers
		zeroes = parallel_reduce(
			blocked_range<size_t>(0, data.size()), 0,
			[&](tbb::blocked_range<size_t> const& r, size_t running_total)
			{
				for (size_t j = r.begin(); j < r.end(); j++)
					running_total += !(data[j] & (1L << i)) ? 1 : 0;
				return running_total;
			},
			plus<size_t>());
		if (zeroes)
			result += 1 << zeroes;
	}
	result += data.empty() ? 0 : (1 << data.size()) - 1; // XXX
	// result += (1 << data.size()) - 1; // XXX
	size_t count = ranges::count_if(data, [](size_t i)
		{ return !i; });
//  return result - ((1 << count) - 1);
	return result - (count ? ((1 << count) - 1) : 0);
}