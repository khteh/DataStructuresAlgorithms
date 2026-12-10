#include "pch.h"
#include "Range.h"
/* https://en.wikipedia.org/wiki/Maximum_subarray_problem
 * Kadane's algorithm
 * https://leetcode.com/problems/maximum-subarray/
 * 100%
 */
long Range::ConsecutiveMaximumSum(vector<long> const& data, vector<long>& result)
{
	vector<long> kadane;
	map<long, vector<long>> results;
	long sum = 0, largest = 0;
	for (vector<long>::const_iterator it = data.begin(); it != data.end(); it++)
	{
		sum += *it;
		if (sum < 0)
		{
			sum = 0;
			kadane.clear();
		}
		else
			kadane.push_back(*it);
		if (sum > largest)
		{
			largest = sum;
			results.emplace(largest, kadane);
		}
	}
	if (results.empty())
	{
		largest = *ranges::max_element(data);
		result.push_back(largest);
	}
	else
		result = results[largest];
	return largest;
}
/*
 * https://leetcode.com/problems/maximum-sum-circular-subarray/description/
 * Kadane's algorithm will give min and max.
 * If all elements < 0: total = minSum => Return kadane's maxSum
 * Return max(maxSum or (total - minSum))
 * 100%
 */
long Range::ConsecutiveMaximumSumCircular(vector<long> const& data)
{
	long sum1 = 0, sum2 = 0, total = 0, minSum = numeric_limits<long>::max(), maxSum = numeric_limits<long>::min();
	for (vector<long>::const_iterator it = data.begin(); it != data.end(); it++)
	{
		total += *it;
		sum1 += *it;
		sum2 += *it;
		maxSum = max(maxSum, sum1);
		if (sum1 < 0)
			sum1 = 0;
		minSum = min(minSum, sum2);
		if (sum2 > 0)
			sum2 = 0;
	}
	return total == minSum ? maxSum : max(maxSum, total - minSum);
}
/*
 * https://www.hackerrank.com/challenges/maximum-subarray-sum/problem
 * https://www.youtube.com/watch?v=u_ft5jCDZXk&t=577s
 * (1) Use (Kadane's algorithm) % m
 * (2) Fact: a % m = (a + m) % m
 *                 = a % m + m % m
 *
 * a[i]: 1 2 -5 4 -8   6 7  3  -7 11 12 (m: 15)
 * sums: 1 3 13 2  9   0 7  10  3 14 11 (S[j] % m)
 *  max: 1 3 13 14 ...
 * S(i...j] = (S[j] - S[i]) % m
 *
 * To make the value positive, + m
 * S(i...j] = (S[j] - S[i] + m) % m
 *
 * So, the problem simplifies to maximizing S[i...j]
 *
 * Analysis:
 * S[j] = 8, j = 7
 * 8 - 1 = 7
 * 8 - 3 = 5
 * 8 - 6 = 2
 * 8 - 10 = -2 (+ 15 ) = 13 <- max
 * 8 - 2 = 6
 * 8 - 0 = 8
 * 8 - 8 = 0
 * 8 - 0 = 8
 * Subtracting S[i] from S[j] with S[i] <= S[j] will ALWAYS yield <= S[j]
 * To maximize, subtract the smallest number of S[i] greater than S[j] from S[j]
 *
 * 100%
 *
 * Using vector::insert gives a sorted list
 * a[i] sum maxSum	sums
 * 1	1	1		[1]
 * 2	3	3		[1 3]
 * -5	13	13		[1 3 13]
 * 4	2	14		[1 (2) 3 13]
 * -8	9   14		[1 1 3 (9) 13]
 * 6	0	14		[(0) 1 1 3 9 13]
 * 7	7	14		[0 1 1 3 (7) 9 13]	max(14, 13)
 * 3	10	14		[0 1 1 3 7 9 (10) 13]
 * -7	3	14		[0 1 1 3 (3) 7 9 10 13] max(14, 11)
 * 11	14	14		[0 1 1 3 3 7 9 10 13 14]
 * 12	11	14		[0 1 1 3 3 7 9 10 (11) 13 14]
 *
 * Using vector::push_back results in unsorted list
 * a[i] sum maxSum	sums
 * 1	1	1		[1]
 * 2	3	3		[1 3]
 * -5	13	13		[1 3 13]
 * 4	2	14		[1 3 13 2]
 * -8	9   14		[1 3 13 2 9]
 * 6	0	14		[1 3 13 2 9 0]
 * 7	7	14		[1 3 13 2 9 0 7] <= max(14, 9) Diff here compared to vector::insert
 * 3	10	14		[1 3 13 2 9 0 7 10]
 * -7	3	14		[1 3 13 2 9 0 7 10 3] <= max(14, 5) Diff here compared to vector::insert
 * 11	14	14		[1 3 13 2 9 0 7 10 3 14]
 * 12	11	14		[1 3 13 2 9 0 7 10 3 14 11]
 */
size_t Range::ConsecutiveMaximumSumModulo(vector<long> const& data, size_t modulo)
{
	size_t maxSum = numeric_limits<size_t>::min(), sum = numeric_limits<size_t>::min();
	vector<size_t> sums; // Using set<size_t> will cause time out!
	for (vector<long>::const_iterator it = data.begin(); it != data.end(); it++)
	{
		sum += *it;
		sum %= modulo;
		maxSum = max(maxSum, sum);
		vector<size_t>::const_iterator it1 = upper_bound(sums.begin(), sums.end(), sum);
		if (it1 != sums.end())
		{
			size_t max1 = (sum - *it1 + modulo) % modulo;
			maxSum = max(maxSum, max1);
		}
		sums.insert(it1, sum); // Insert item before it1
	}
	return maxSum;
}
/* https://leetcode.com/problems/maximum-product-subarray/
 * 100%
 */
long Range::ConsecutiveLargestProduct(vector<long> const& data)
{
	long maxproduct = numeric_limits<long>::min(), max_ending_here = 1, min_ending_here = 1;
	bool zero = false;
	for (vector<long>::const_iterator it = data.begin(); it != data.end(); it++)
		if (!*it)
		{
			zero = true;
			maxproduct = max(maxproduct, 0L);
		}
		else if (*it > 0)
		{
			min_ending_here = zero ? 1 : min(1L, min_ending_here * *it); // -ve * +ve
			max_ending_here = zero ? *it : max_ending_here * *it;
			zero = false;
			maxproduct = max(maxproduct, max_ending_here);
		}
		else
		{ // < 0
			if (!zero)
			{
				long tmp = max_ending_here;
				if (min_ending_here * *it > 0)
				{
					max_ending_here = min_ending_here * *it;
					maxproduct = max(maxproduct, max_ending_here);
				}
				else
					max_ending_here = 1;
				min_ending_here = min(1L, tmp * *it); // +ve * -ve
			}
			else
			{
				min_ending_here = *it;
				max_ending_here = 1;
			}
			zero = false;
		}
	return maxproduct;
}
/* https://leetcode.com/problems/minimum-size-subarray-sum/
* Given an array of positive integers nums and a positive integer target, return the minimal length of a subarray whose sum is greater than or equal to target.
* If there is no such subarray, return 0 instead.
*  100%
 0 1 2 3 4 5
[2,3,1,2,4,3] target: 7
 j     i		sum: 8 count: 4
   j   i		sum: 6 count: 3
   j     i		sum: 10 count: 4
	 j   i		sum: 7 count: 3
	   j i		sum: 6
	   j   i	sum: 9 count: 3
		 j i	sum: 7 count: 2
[1 4 4] target: 4
 j i     sum: 5 count: 2
   i,j   sum: 4 count: 1
	 i,j sum: 4 count: 1
*/
long Range::MinSumSubSequence(size_t target, vector<size_t> const& data)
{
	size_t count = numeric_limits<size_t>::max();
	size_t sum = 0;
	for (size_t i = 0, j = 0; i < data.size(); i++)
	{
		sum += data[i];
		for (; sum >= target; j++)
		{
			sum -= data[j];
			count = min(count, i - j + 1);
		}
	}
	return count == numeric_limits<size_t>::max() ? -1 : count;
}
/*
 * https://www.hackerrank.com/challenges/minimum-loss/problem
 * 100%
 */
size_t Range::MinimumLoss(vector<size_t> const& data)
{
	map<size_t, size_t, greater<size_t>> prices;
	for (size_t i = 0; i < data.size(); i++)
		prices.emplace(data[i], i);
	size_t minPrice = numeric_limits<size_t>::max();
	for (map<size_t, size_t, greater<size_t>>::iterator it = prices.begin(); it != prices.end(); it++)
	{
		size_t index = it->second;
		map<size_t, size_t, greater<size_t>>::iterator it1 = find_if(next(it), prices.end(), [index](const auto& it2)
			{ return it2.second > index; });
		if (it1 != prices.end() && it1->first < it->first)
			minPrice = min((it->first - it1->first), minPrice);
	}
	return minPrice;
}
/* https://www.hackerrank.com/challenges/new-year-chaos/problem
 * 100%
 * 0 1 2 3 4 5 6 7 <- i
 * 1 2 5 3 7 8 6 4
 * i: 7 -> bribes: [5, 7, 8, 6]
 * i: 6 -> bribes: [7, 8]
 * i: 5 -> bribes: []
 * i: 4 -> bribes: []
 * i: 3 -> bribes: [5]
 * i: 2 -> bribes: []
 * i: 1 -> bribes: []
 * i: 0 -> bribes: []
 *
 * 0 1 2 3 4 <- i, maxBribes = 2
 * 2 1 5 3 4
 * i: 4 -> [5]
 * i: 3 -> [5]
 * i: 2 ->
 * i: 1 -> [2]
 * i: 0 ->
 *
 * 0 1 2 3 4 <- i, maxBribes = 3
 * 2 5 1 3 4
 * i: 4 -> [5]
 * i: 3 -> [5]
 * i: 2 -> [2, 5]
 * i: 1 ->
 * i: 0 ->
 *
 * 0 1 2 3 4 <- i, maxBribes = 4
 * 5 2 1 3 4
 * i: 4 -> [5]
 * i: 3 -> [5]
 * i: 2 -> [5, 2]
 * i: 1 -> [5]
 * i: 0
 */
long Range::MinimumBribes(size_t maxBribes, vector<long> const& data)
{
	long bribes = 0;
	for (long i = data.size() - 1; i >= 0; i--)
	{
		/*
		 * 0 1 2 3 4 5 6 7 <- i
		 * 1 2 5 3 7 8 6 4
		 * i: 7 -> bribes: [5, 7, 8, 6]
		 * i: 6 -> bribes: [7, 8]
		 * i: 5 -> bribes: []
		 * i: 4 -> bribes: []
		 * i: 3 -> bribes: [5]
		 * i: 2 -> bribes: []
		 * i: 1 -> bribes: []
		 * i: 0 -> bribes: []
		 */
		if (data[i] - (i + 1) > (long)maxBribes)
			return -1;
		for (long j = max<long>(0L, data[i] - maxBribes); j < i; j++)
			if (data[j] > data[i])
				bribes++;
	}
	return bribes;
}
/* https://www.hackerrank.com/challenges/pylons/problem
100%
i: 0 1 2 3 4 5 6
   0 1 1 1 0 0 0 (k:3)
   i:0 [2, 0] j:2
			 i:5 [6, 3] j: 3
			   i:6 [6, 4] result: -1

i: 0 1 2 3 4 5
   0 1 1 1 1 0 (k:2)
   i:0 [1,0] j:1
		 i:3 [4,2] j:4 result: 2

i: 0 1 2 3
   1 0 1 0 (k:2)
   i:0 [1,0] j:0
	   i:2 [3, 1] j:2 result: 2

i: 0 1 2 3
   0 1 1 0 (k:2)
   i:0 [1,0] j:1
		 i:3 [3, 2] j: 2 result: 2

i: 0 1 2 3 4
   0 1 0 1 0 (k:3)
   i:0 [2,0] j:1
		   i:4 [4, 2] j: 3 result: 2
 */
long Range::MinEnergyInstallations(vector<size_t>& data, long k)
{
	vector<size_t> installations;
	for (size_t i = 0; i < data.size(); i = installations.back() + k)
	{
		bool found = false;
		for (long j = min<size_t>(data.size() - 1, i + k - 1), lowerbound = installations.empty() ? 0 : installations.back() + 1; !found && j >= lowerbound; j--)
			if (data[j])
			{
				found = true;
				installations.push_back(j);
			}
		if (!found)
			return -1;
	}
	return installations.size();
}
/* https://www.hackerrank.com/challenges/candies/problem
Note that when two children have equal rating, they are allowed to have different number of candies.
100%
1 1 1 1 1 -> 5

4 5 6 5 4 -> 1 2 3 2 1 = 9

4 5 6 4 5 -> 1 2 3 2 3 -> 1 2 3 1 2 = 9

6 5 3 4 1 -> 3 2 1 2 1 = 9

6 5 4 2 3 -> 4 3 2 1 2 = 12

4 5 6 6 6 5 4 -> 1 2 3 2 1 0 -1 -> 1 2 3 2 1 2 1 = 12

4 5 6 6 6 4 5 -> 1 2 3 1 2 1 2 = 12

6 5 3 3 3 4 1 -> 3 2 1 1 1 2 1 = 11

6 5 4 4 4 2 3 -> 3 2 1 1 1 2 3 = 13

4 6 4 5 6 2
1 2 1 2 3 1

2 4 2 6 1 7 8 9 2 1
1 2 1 2 1 2 3 4 3 2 -> 1 2 1 2 1 2 3 4 3 1 -> 1 2 1 2 1 2 3 4 2 1

2 4 3 5 2 6 4 5
1 2 1 2 1 2 1 2

6 5 4 4 4 2 3 -> 3 2 1 2 1 2 3 = 14
 */
size_t Range::MinimumCandies(vector<size_t> const& data)
{
	vector<size_t> result(data.size(), 1);
	for (size_t i = 0; i < data.size() - 1; i++)
		if (data[i] < data[i + 1])
			result[i + 1] = result[i] + 1;
	for (size_t i = data.size() - 1; i >= 1; i--)
		if (data[i - 1] > data[i] && result[i - 1] <= result[i])
			result[i - 1] = result[i] + 1;
	size_t sum = parallel_reduce(
		blocked_range<size_t>(0, result.size()), 0uz,
		[&](tbb::blocked_range<size_t> const& r, size_t running_total)
		{
			for (size_t i = r.begin(); i < r.end(); i++)
				running_total += result[i];
			return running_total;
		},
		plus<size_t>());
	return sum;
}
/*
 * https://app.codility.com/programmers/task/longest_nonnegative_sum_slice/
 * https://app.codility.com/programmers/challenges/ferrum2018/
 * Find the longest sequence when the graph crosses a previous point. The crossing point is when negative becomes positive and vice versa
 * 100%
 */
long Range::LongestNonNegativeSumSlice(vector<long> const& data)
{
	// -1, -1, -1, -1, -1, -1, 1 (max_len = max(1, 6 - 4) = 2), 1 (max_len = max(2, 7 - 3) = 4)
	//  1,  1,  1,  1,  1,  1,-1 (max_len = max(6, 6 - 4) = 6),-1 (max_len = max(6, 7 - 3) = 6)
	map<long, size_t> sums;
	long sum = 0;
	size_t max_len = 0;
	for (size_t i = 0; i < data.size(); i++)
	{
		sum += data[i];
		if (sum >= 0)
			max_len = i + 1;
		else if (data[i] >= 0 && !max_len)
			max_len = 1;
		if (sums.count(sum))
			max_len = max(max_len, i - sums[sum]);
		else
			sums.emplace(sum, i);
	}
	return max_len;
}
size_t Range::LongestUpDownAlternatingSubSequence(vector<long> const& data, vector<long>& result)
{
	map<size_t, vector<long>> sequences;
	direction_t direction = Direction::NoChange, flag = Direction::NoChange;
	size_t count = 0, start = 0, index = 0;
	if (data.size() > 1)
		for (vector<long>::const_iterator it = data.begin() + 1; it != data.end(); it++, index++)
		{
			flag = *it > *(it - 1) ? Direction::Up : *it < *(it - 1) ? Direction::Down
				: Direction::NoChange;
			if (flag != direction)
			{
				count++;
				direction = flag;
			}
			else
			{
				direction = Direction::NoChange;
				if (!sequences.count(index - start))
				{
					vector<long> tmp(data.begin() + start, it);
					sequences.emplace(index - start, tmp);
				}
				start = index;
			}
		}
	if (!sequences.empty())
		result = sequences.rbegin()->second;
	return result.size();
}
/*        1 2 3 4 5 6 (sum: 8)
 * diff:  7 6 5 4 3 2
 * pairs: 1 2 3 4 . .  <= 2 pairs: {[3,5], [2,6]}
 *
 * 	     1 2 3 4 5 6 5 (sum: 8)
 * diff: 7 6 5 4 3 2 3
 * pairs:1 2 3 4 . .    <= 2 pairs: {[3,5], [2,6]}
 */
size_t Range::SumPairs(size_t sum, vector<size_t> const& data)
{
	size_t count = 0;
	size_t diff;
	set<size_t> pairs, duplicates;
	for (vector<size_t>::const_iterator it = data.begin(); it != data.end(); it++)
	{
		diff = sum - *it;
		if (pairs.count(diff) && !duplicates.count(diff))
		{
			count++;
			duplicates.emplace(diff);
		}
		else
			pairs.emplace(*it);
	}
	return count;
}
/*
https://www.hackerrank.com/challenges/icecream-parlor/problem
100%
*/
void Range::SumPairs(size_t sum, vector<size_t> const& data, vector<size_t>& result)
{
	size_t diff;
	map<size_t, size_t> pairs;
	set<size_t> duplicates;
	for (size_t i = 0; i < data.size(); i++)
	{
		diff = sum - data[i];
		if (pairs.count(diff) && !duplicates.count(diff))
		{
			result.push_back(pairs[diff]);
			result.push_back(i);
			duplicates.emplace(diff);
		}
		else
			pairs.emplace(data[i], i);
	}
}
/* https://leetcode.com/problems/product-of-array-except-self/
 * 100%
 */
vector<long> Range::ProductExceptSelf(vector<long> const& nums)
{
	vector<long> result(nums.size(), 1);
	/*
		1 2 3 4
		1 1 2 6 <- Accumulate forward
	*/
	for (size_t i = 0; i < nums.size() - 1; i++)
		result[i + 1] = result[i] * nums[i];
	/*
	   1  2   3 4
	   1  1   2 6 <- Accumulate forward
	   24 12  8 6 <- Accumulate backward
	   i:3 productSum:1  result[3]: 6  productSum:4
	   i:2 productSum:4  result[2]: 8  productSum:12
	   i:1 productSum:12 result[1]: 12 productSum:24
	   i:0 prodcutSum:24 result[0]: 24 productSum:24
	*/
	long productSum = 1;
	for (long i = nums.size() - 1; i >= 0; i--)
	{
		result[i] *= productSum;
		productSum *= nums[i];
	}
	return result;
}
// 2 1 1 2 => (2+1)*(2+1) = 9
// 2 3 3 2 :
// (1) 2 + 3 + 3 + 2 = 10
// (2) 2 * 3 * 3 * 2 = 36
// (3) (2 + 3) * (3 + 2) = 25
// (4) 2 + (3 * 3) + 2 = 11
widest_unsigned_int Range::FindMax(vector<widest_unsigned_int> const& data)
{
	vector<widest_unsigned_int> result;
	if (data.size() == 1)
		return data[0];
	else if (data.size() == 2)
		return (data[0] * data[1] > data[0] + data[1]) ? data[0] * data[1] : data[0] + data[1];
	else
		for (vector<widest_unsigned_int>::const_iterator it = data.begin(); it != data.end(); it += 2)
			if (it <= data.end() - 2)
				result.push_back((*it + *(it + 1)) > (*it * *(it + 1)) ? (*it + *(it + 1)) : (*it * *(it + 1)));
			else
				result.push_back(*it);
	return FindMax(result);
}
/*
 * https://www.geeksforgeeks.org/maximum-value-pair-array/
 * Start from MSB, add the bit to the result if there are 2 elements having the same prefix value when ANDed
 */
widest_unsigned_int Range::MaxAndPair(vector<widest_unsigned_int> const& data)
{
	widest_unsigned_int result = 0;
	for (widest_unsigned_int msb = 1 << BitCount(*ranges::max_element(data)) - 1, pattern = result | msb; msb > 0; msb >>= 1, pattern = result | msb)
	{
		size_t count = 0;
		for (vector<widest_unsigned_int>::const_iterator it = data.begin(); count < 2 && it != data.end(); it++)
			if ((*it & pattern) == pattern)
				count++;
		if (count >= 2)
			result |= msb;
	}
	return result;
}
/*
https://www.geeksforgeeks.org/maximum-xor-of-two-numbers-in-an-array/
n: [1, 2, 3, 4, 5, 6, 7]
msb: 100b
mask: 100b
prefixes: [0, 0, 0, 100b, 100b, 100b, 100b] = {0, 100b}
result: 0
maxx: 100b
maxx ^ prefix: 100b ^ 0 = 100b => result = 100b

msb = 10b
mask: 110b
prefixes: [0, 10b, 10b, 100b, 100b, 100b, 100b, ] = {0, 10b, 100b}
result = 100b
maxx: 110b
maxx ^ prefix: 110b ^ 0 = 110b => not found
			   110b ^ 10b = 100b => result = 110b
			   110b ^ 100b = 10b => result = 110b

msb: 1b
mask: 111b
prefixes: [1,2,3,4,5,6,7]
result = 110b
maxx: 0x111
maxx ^ prefix: 111b ^ 1 = 110b => result = 111b
*/
widest_unsigned_int Range::MaxXorPair(vector<widest_unsigned_int> const& data)
{
	widest_unsigned_int result = 0;
	set<widest_unsigned_int> prefixes;
	for (widest_unsigned_int msb = 1 << BitCount(*ranges::max_element(data)) - 1, mask = msb; msb > 0; msb >>= 1, mask |= msb)
	{
		prefixes.clear();
		for (vector<widest_unsigned_int>::const_iterator it = data.begin(); it != data.end(); it++)
			prefixes.emplace(*it & mask);
		widest_unsigned_int maxx = result | msb;
		/*
		 Find a pair in the prefixes where a ^ b == maxx
		 1 ^ 2 = 3 => 1 = 3 ^ 2
					  2 = 3 ^ 1
		 a ^ b = maxx => a = maxx ^ b (True if a is in the prefixes set)
						 b = maxx ^ a (True if b is in the prefixes set)
		*/
		for (set<widest_unsigned_int>::const_iterator it = prefixes.begin(); it != prefixes.end(); it++)
			if (prefixes.count(*it ^ maxx))
			{
				result = maxx;
				break;
			}
	}
	return result;
}
/* 0 1 2 3 4 5 6 7 8 9
 *         ^ (10 / 2 - 1)
 * (0,9), (0,8)	2
 * (1,9), (1,8), (1,7), 3
 * (2,9), (2,8), (2,7), (2,6), 4
 * (3,9), (3,8), (3,7), (3,6), (3,5) 5
 * (4,9), (4,8), (4,7), (4,6), (4,5), (4,4) 6
 * (5,9), (5,8), (5,7), (5,6), (5,5) 5
 * (6,9), (6,8), (6,7), (6,6) 4
 * (7,9), (7,8), (7,7) 3
 * (8,9), (8,8) 2
 * (9,9) 1
 * Count = 35

 * 0 1 2 3 4 5 6 7 8 9 10
 *         ^ (11 / 2 - 1)
 * (0,10), (0,9), (0,8)	3
 * (1,10), (1,9), (1,8), (1,7), 4
 * (2,10), (2,9), (2,8), (2,7), (2,6), 5
 * (3,10), (3,9), (3,8), (3,7), (3,6), (3,5) 6
 * (4,10), (4,9), (4,8), (4,7), (4,6), (4,5), (4,4) 7
 * (5,10), (5,9), (5,8), (5,7), (5,6), (5,5) 6
 * (6,10), (6,9), (6,8), (6,7), (6,6) 5
 * (7,10), (7,9), (7,8), (7,7) 4
 * (8,10), (8,9), (8,8) 3
 * (9,10), (9,9) 2
 * Count = 45
 */
size_t Range::GreaterThanSumPairs(size_t sum, vector<size_t> const& data)
{
	size_t count = 0, count1;
	for (size_t i = 0; i <= data.size() / 2 - 1; i++)
	{
		count1 = 0;
		for (long j = data.size() - 1; j >= 0 && data[i] + data[j] >= sum && i <= j; j--)
			count1++;
		if (!i && count1)
			count += count1 - 1;
		if (i != data.size() / 2 - 1)
			count1 *= 2;
		count += count1;
	}
	return count;
}
/* https://leetcode.com/problems/3sum/
 * 100%
 */
vector<vector<long>> Range::TripletsZeroSum(vector<long>& nums)
{
	set<vector<long>> result;
	if (nums.empty() || nums.size() < 3)
		return vector<vector<long>>();
	ranges::sort(nums);
	// -1,0,1,2,-1,-4 => -1, -1, 0, 1, 2, 4
	// -4,-1,-1,0,1,2
	for (size_t i = 0; i < nums.size(); i++)
		for (size_t j = i + 1, k = nums.size() - 1; j < k;)
		{
			long sum = nums[i] + nums[j] + nums[k];
			if (!sum)
				result.insert(vector<long>{nums[i], nums[j++], nums[k--]});
			else if (sum < 0)
				j++;
			else
				k--;
		}
	return vector<vector<long>>(result.begin(), result.end());
}
/* https://leetcode.com/problems/4sum/
 * 100%
 */
vector<vector<long>> Range::QuadrupletsSum(long target, vector<long>& nums)
{
	set<vector<long>> result;
	if (nums.empty() || nums.size() < 4)
		return vector<vector<long>>();
	ranges::sort(nums);
	// -1,0,1,2,-1,-4 => -1, -1, 0, 1, 2, 4
	// -4,-1,-1,0,1,2
	for (size_t i = 0; i < nums.size(); i++)
		for (size_t j = i + 1, k = nums.size() - 1; j < k; j++)
			for (size_t l = j + 1, m = k; l < m;)
			{
				long sum = nums[i] + nums[j] + nums[l] + nums[m];
				if (sum == target)
					result.insert(vector<long>{nums[i], nums[j], nums[l++], nums[m--]});
				else if (sum < target)
					l++;
				else
					m--;
			}
	return vector<vector<long>>(result.begin(), result.end());
}
/* https://www.hackerrank.com/challenges/pairs/problem
 * 100%
 *       1 2 3 4 5 6 (diff: 1)
 * tmp:  2 3 4 5 6 7
 * count:1 2 3 4 5  	=> 5 pairs
 */
size_t Range::NumberDiffPairs(long diff, vector<long> const& numbers)
{
	size_t count = 0;
	set<long> pairs(numbers.begin(), numbers.end());
	long tmp;
	for (vector<long>::const_iterator it = numbers.begin(); it != numbers.end(); it++)
	{
		tmp = *it + diff;
		if (pairs.count(tmp))
			count++;
	}
	return count;
}
size_t Range::NumberDiffPairs(long diff, set<long> const& numbers)
{
	size_t count = 0;
	long tmp;
	set<long>::iterator srcIt;
	for (set<long>::const_iterator it = numbers.begin(); it != numbers.end(); it++)
	{
		tmp = diff + *it;
		srcIt = numbers.find(tmp);
		if (srcIt != numbers.end())
			count++;
	}
	return count;
}
/*
	https://www.hackerrank.com/challenges/sherlock-and-cost/problem
	100%
4 7 9
i: 1
hl = 4 - 1 = 3 {4 1 9}
lh = 7 - 1 = 6 {1 7 9}
hh = 7 - 4 = 3 {4 7 9}
l = max(0, 0+3) = 3
h = max(0+3, 0+6) = 6

i: 2
hl = 7 - 1 = 6 {4 7 1}
lh = 9 - 1 = 8 {4 1 9}
hh = 9 - 7 = 2 {4 7 9}
l = max(3, 6+6) = 12
h = max(6+2, 3+8) = 11
*/
size_t Range::SherlockAndCost(vector<size_t> const& data)
{
	/*
		lh: low to high from data[i - 1]=1 to data[i]
		hl: high to low from data[i - 1] to data[i]=1
		hh: hight to high from data[i - 1] to data[i]
	*/
	size_t l = 0, h = 0, lh, hh, hl, newLow, newHigh;
	for (size_t i = 1; i < data.size(); i++)
	{
		lh = abs((long)data[i] - 1);
		hl = abs((long)data[i - 1] - 1);
		hh = abs((long)data[i] - (long)data[i - 1]);

		newLow = max(l, h + hl);
		newHigh = max(h + hh, l + lh);

		l = newLow;
		h = newHigh;
	}
	return max(l, h);
}
/* https://leetcode.com/problems/wiggle-subsequence/
 * 100%
 * 1 17 5 10 13 15 10 5 16 8
 * 1 17 5 15 5 16 8
 *
 * 1 17 5 10 13 15 12 5 16 8
 * 1 17 5 15 5 16 8
 *
 * 1 17 5 10 13 11 12 5 16 8
 * 1 17 5 13 11 12 5 16 8
 */
vector<size_t> Range::WiggleMaxLength(vector<size_t> const& nums)
{
	vector<size_t> result;
	bool direction = false; // false: down. true: up
	if (nums.empty())
		return result;
	result.push_back(nums.front());
	for (vector<size_t>::const_iterator it = nums.begin(); it != nums.end(); it++)
	{
		if (*it < result.back())
		{
			if (result.size() == 1 || direction)
				result.push_back(*it);
			else if (!direction && *it < result.back())
				result.back() = *it;
			direction = false;
		}
		else if (*it > result.back())
		{
			if (result.size() == 1 || !direction)
				result.push_back(*it);
			else if (direction && *it > result.back())
				result.back() = *it;
			direction = true;
		}
	}
	return result;
}
/* https://leetcode.com/problems/contains-duplicate-iii/
* Given an integer array nums and two integers k and t, return true if there are two distinct indices i and j in the array such that
* abs(nums[i] - nums[j]) <= t and abs(i - j) <= k.
* 100%

Test cases:
[2147483647,-1,2147483647] => false
k: 1
t: 2147483647

[2147483647,-1,2147483647] => false
k: 1
t: -2147483648L (0xFFFF_FFFF_8000_0000)

[10,-1,10] => false
k: 1
t: 10

[-2147483648,2147483647] => [0x80000_000, 0x7FFF_FFFF] => false
k: 1
t: 1
*/
bool Range::ContainsNearbyAlmostDuplicate(vector<widest_signed_int> const& nums, widest_signed_int k, widest_signed_int t)
{
	multiset<widest_signed_int> buckets;
	if (k > 0 && t >= 0)
	{ // Absolute diff. t >= 0. k = 0 means diff is 0.
		for (size_t i = 0; i < nums.size(); i++)
		{
			if (i > k)
				buckets.erase(nums[i - k - 1]);
			multiset<widest_signed_int>::iterator it = buckets.lower_bound(nums[i] - t); // >= nums[i] - t
			if (it != buckets.end() && *it <= (nums[i] + t))
				return true;
			buckets.emplace(nums[i]);
		}
	}
	return false;
}
/*
 * https://www.hackerrank.com/challenges/array-splitting/problem
 * 100%
 */
size_t Range::VectorEqualSplit(vector<size_t> const& data)
{
	set<size_t> unique(data.begin(), data.end());
	size_t result = 0, i = 0, left = 0;
	if (data.size() < 2)
		return result;
	/*
	The result is wrong and fails the hackerrank challenge if '0' is used as identity in parallel_reduce / ranges::fold_left / accumulate.
	That literal is an int, so the total is squeezed through 32 bits whatever type you replace int with. In the test, only the size_t version with that 0 left unchanged gave wrong answers:
	So even though your lambda adds in size_t, TBB stores each chunk’s result as an int, combines them as ints, and returns an int. Then:

	1. Each partial sum is cut down to 32 bits when it’s converted to int.
	2. size_t right = <that int>: when the 32-bit value has its top bit set, it’s negative as an int, and converting a negative int to size_t sign-extends it to a huge number.
	3. left is added up in real size_t, without this cut, so left never equals right, and the function returns 0.

	From the test: {10⁹, 10⁹, 10⁹, 10⁹} sums to 4,000,000,000. The answer is 2: split in the middle, then each half again. With size_t, right came out as 18,446,744,073,414,584,320, so the function returned 0.
	Why the 32-bit versions “work”

	1. With uint32_t or int, every sum is already kept to 32 bits, so the cut in step 1 loses nothing. left and right are both totals modulo 2³², computed the same way, so left == right still finds the true midpoint. It works because both sides overflow identically, not because the sums fit. Two caveats:
	2. With int, the overflow is technically undefined behaviour. It works with GCC in practice, but a compiler is allowed to assume it never happens. A sanitizer build of the real input would report it. uint32_t wraps around by definition, so that version is at least well defined.

	Equal modulo 2³² isn’t equal. The sums can reach 2¹⁴ × 10⁹ ≈ 1.6 × 10¹³, far beyond 2³². Two sides whose true totals differ by an exact multiple of 2³² would look equal. That’s unlikely in HackerRank’s data, but possible.
	*/
	size_t right = parallel_reduce(
		blocked_range<size_t>(0, data.size()), size_t{ 0 } /* 0 is an int → TBB's Value type is int */,
		[&](tbb::blocked_range<size_t> const& r, size_t running_total)
		{
			for (size_t j = r.begin(); j < r.end(); j++)
				running_total += data[j];
			return running_total;
		},
		plus<size_t>());
	if (!right)
		return data.size() - 1; // [0 0 0] -> [0 0] [0] -> [0] [0]
	else if (unique.size() == 1 && data[0] && (right % 2 || data.size() % 2)) // [1 1 1] -> cannot split!
		return 0;
	else
		for (; i < data.size() && left != right; left += data[i], right -= data[i++])
			;
	if (left == right && i < data.size())
	{
		result++;
		vector<size_t> leftSplit = vector<size_t>(data.begin(), data.begin() + i);
		vector<size_t> rightSplit = vector<size_t>(data.begin() + i, data.end());
		result += max(VectorEqualSplit(leftSplit), VectorEqualSplit(rightSplit));
	}
	return result;
}
/* https://www.hackerrank.com/challenges/almost-sorted/problem
   100%
4 2
2 4 : swap
2 -2

3 1 2
1 2 3 : No
2 -1 -1

1 3 2 4
1 2 3 4 : Swap 1 2
0 1 -1 0

1 4 2 3
1 2 3 4 : No
0 2 -1 -1 : 0

1 4 3 5 2
1 2 3 4 5 : No
0 2 0 1 -3: 0

1 4 3 2
1 2 3 4 : Swap 1 3
0 2 0 -2

1 5 4 3 2
1 2 3 4 5: Reverse 1-4
0 3 1 -1 -3

1 5 3 4 2
1 2 3 4 5: Swap 1 4
0 3 0 0 -3

4 2
2 4 : Swap 0 1
2 -2

1 5 4 3 2 6
1 2 3 4 5 6	: Reverse 1 4
0 3 1 -1 -3 0

43 65 1  98 99 101
1  43 65 98 99 101 : No
42 22 -64 0 0  0

2 3 1 4 5 6
1 2 3 4 5 6 : No
1 1 -2 0 0 0
*/
string Range::AlmostSorted(vector<long> const& arr)
{
	ostringstream oss;
	vector<long> sorted(arr);
	ranges::sort(sorted);
	vector<long> diff;
	long positive = -1, sum = 0;
	for (size_t i = 0; i < arr.size(); i++)
	{
		long delta = arr[i] - sorted[i];
		if (delta > 0 && positive < 0)
			positive = i;
		if (positive >= 0)
		{ // Start tracking from the first positive delta to minimize space complexity
			size_t index = i - positive;
			diff.push_back(delta);
			sum += diff[index];
			if (diff[index] < 0 && !sum)
			{
				size_t positives = ranges::count_if(diff, [](long i)
					{ return i > 0; });
				size_t negatives = ranges::count_if(diff, [](long i)
					{ return i < 0; });
				if (diff[index] + diff[0])
					return "no";
				else if (positives == 1 && negatives == 1)
				{
					if (!oss.str().empty())
						return "no";
					oss << "swap " << positive + 1 << " " << i + 1;
				}
				else if (i > (size_t)(positive + 1))
				{
					if (!oss.str().empty())
						return "no";
					oss << "reverse " << positive + 1 << " " << i + 1;
				}
			}
		}
	}
	return oss.str().empty() ? "no" : oss.str();
}
/*
 * https://www.hackerrank.com/challenges/picking-numbers/problem
 * 100%
 */
size_t Range::PickNumbersFromRange(vector<size_t> const& data)
{
	size_t max = 0;
	for (vector<size_t>::const_iterator it = data.begin(); it != data.end(); it++)
	{
		size_t value = *it;
		size_t cnt = ranges::count_if(data, [&value](size_t j)
			{ return j == value; });
		size_t oneless = 0;
		if (value > 0)
			oneless = ranges::count_if(data, [&value](size_t j)
				{ return j == (value - 1); });
		size_t onemore = ranges::count_if(data, [&value](size_t j)
			{ return j == (value + 1); });
		cnt = cnt + oneless > cnt + onemore ? cnt + oneless : cnt + onemore;
		if (cnt > max)
			max = cnt;
	}
	return max;
}
/*
 * https://www.hackerrank.com/challenges/manasa-and-stones/problem
 * 100%
 * 3 1 1
 * 000 : 0 1 2
 * 001 : 0 1 2
 * 010 : 0 1 2
 * 011 : 0 1 2

 * 3 1 2
 * 000 : 0 1 2
 * 001 : 0 1 3
 * 010 : 0 2 3
 * 011 : 0 2 4
 *
 * 4 10 10
 * 0000 : 0 10 20 30
 * 0001 : 0 10 20 30
 * ...
 *
 * 4 10 100
 * 0000 : 0 10 20 30
 * 0001 : 0 10 20 120
 * 0010 : 0 10 110 120
 * 0011 : 0 10 110 210
 * 0100 : 0 100 110 120
 * 0101 : 0 100 110 210
 * 0110 : 0 100 200 210
 * 0111 : 0 100 200 300
 */
vector<long> Range::LastNumbers(size_t n, long a, long b)
{
	vector<long> result;
	long diff = abs(a - b), num = min(a, b) * (n - 1), maximum = max(a, b) * (n - 1);
	if (a == b)
		return vector<long>{num};
	result.resize(((maximum - num) / diff) + 1);
	ranges::generate(result, [n = num, diff]() mutable
		{ long result = n; n += diff; return result; });
	return result;
}
/*
 * https://www.hackerrank.com/challenges/non-divisible-subset/problem
 * Return the max subsequence where (sum of any 2 numbers) % k != 0
 * (x + y) % k != 0
 * for any x, y=(k - x) will make the remainder 0
 * for any y, x=(k - y) will make the remainder 0
 * x + (k - x) = k
 * (k - y) + y = k
 * Any 2 numbers with remainder 0, when added will also result in remainder 0
 *
 * case k is even and p=k-q: Cannot have two numbers which have remainder=k/2 and k/2 at the same time.
k:4 k/2 = 2
x:6 6%4 = 2
y:2 2%4 = 2 sum(remainders) = 4
(6+2)%4 = 0

k:6 6/2 = 3
x:9 9%6 = 3
y:3 3%6 = 3 sum(remainders) = 6
(9+3)%6 = 0

 * Ex: x:5 y:1 k:3 (No)
5 % 3 = 2
1 % 3 = 1 sum(remainders) = k

Ex: x:5 y:7 k:3 (No)
5 % 3 = 2
7 % 3 = 1 sum(remainders) = k

Ex: x:5 y:8 k:3 (Yes)
13 % 3 = 1
5 % 3 = 2
8 % 3 = 2 sum(remainders) = 4 != k

Ex: x:5 y:9 k:3 (Yes)
14 % 3 = 2
5 % 3 = 2
9 % 3 = 0 sum(remainders) = 2 != k

 * 100%
 */
size_t Range::MaxNonDivisableSubset(vector<size_t> const& data, size_t k)
{
	vector<size_t> counts(k, 0);
	for (vector<size_t>::const_iterator it = data.begin(); it != data.end(); it++)
		counts[(*it) % k]++;				   // Index is the remainder: num mod k
	size_t result = min<size_t>(counts[0], 1); // case p = 0; q = 0
	bool even = !(k % 2);
	for (size_t i = 1; i <= k / 2; i++)
		result += (even && i == k / 2) ? min<size_t>(counts[i], 1) : max(counts[i], counts[k - i]);
	return result;
}
/*
 * https://www.hackerrank.com/challenges/hackerland-radio-transmitters/problem
 * 100%
(k:1) 1 2 3 5 9
 * 1, 2, 3, 5, 9 (k:1)
 *    c
 *          c
 * 1, 2, 3, 4, 5 (k:1)
 *    c
 *             c
(k:2) 9, 5, 4, 2, 6, 15, 12  => [2], [4, 5, 6], [9], [12], [15]
 * 2, 4, 5, 6, 9, 12, 15
 *    c
 *             c
 *                 c
 *                     c
(k: 2) 7, 2, 4, 6, 5, 9, 12, 11 => [2], [4], [5], [6], [7], [9], [11], [12]
 * 2, 4, 5, 6, 7, 9, 11, 12
 *    c
 *                c
 *                        c
 */
size_t Range::HackerlandRadioTransmitters(vector<size_t>& data, long k)
{
	ranges::sort(data);
	set<size_t> dataset(data.begin(), data.end());
	vector<size_t> installations;
	for (vector<size_t>::const_iterator it = data.begin(); it != data.end();)
	{
		size_t center = *it + k;
		for (; !dataset.count(center); center--)
			;
		installations.push_back(center);
		for (size_t end = center + k; it != data.end() && *it <= end; it++)
			;
	}
	return installations.size();
}
/*
 * https://www.hackerrank.com/challenges/sherlock-and-minimax
 * Find a value between p and q which provides the maximum of min(abs(data[i] - M))
 *
 * 100%
 */
size_t Range::SherlockAndMinimax(vector<size_t>& data, size_t p, size_t q)
{
	ranges::sort(data);
	if (q < data[0])
		return p;
	else if (p > data[data.size() - 1])
		return q;
	long maxOfMinAbs = numeric_limits<long>::min(), result, mid = data[0], diff;
	if (p < data[0]) // Checkout the head of the data
	{
		maxOfMinAbs = data[0] - p;
		result = p;
	}
	for (size_t i = 0; i < data.size() && mid < q; i++)
	{
		mid = data[i] + (data[i + 1] - data[i]) / 2;
		if (mid >= p && mid <= q)
		{
			diff = min(mid - data[i], data[i + 1] - mid);
			if (diff > maxOfMinAbs)
			{
				maxOfMinAbs = diff;
				result = mid;
			}
		}
		else if (mid < p)
		{
			diff = data[i + 1] - p;
			if (diff > maxOfMinAbs)
			{
				maxOfMinAbs = diff;
				result = p;
			}
		}
		else if (mid > q)
		{
			diff = q - data[i];
			if (diff > maxOfMinAbs)
			{
				maxOfMinAbs = diff;
				result = q;
			}
		}
	}
	if (data[data.size() - 1] < q) // Check out the tail of the data
	{
		diff = q - data[data.size() - 1];
		if (diff > maxOfMinAbs)
		{
			maxOfMinAbs = diff;
			result = q;
		}
	}
	return result;
}
/*
 * https://www.hackerrank.com/challenges/chief-hopper/problem
 * 100%
3 2
3 3
3 4
2 3
1 2

4 3
4 4
3 3
2 2
2 4

4 4
3 4
2 4

3 1
4 6
2 4
*
 */
size_t Range::ChiefHopper(vector<size_t> const& data)
{
	size_t e = 0;
	for (vector<size_t>::const_reverse_iterator it = data.rbegin(); it != data.rend(); it++)
		e = (size_t)ceil((e + *it) / 2.0);
	return e;
}
/* https://www.hackerrank.com/challenges/flatland-space-stations/problem
 * 100%
 */
size_t Range::MaxClosestDistance(size_t n, vector<size_t>& c)
{
	size_t distance = 0;
	ranges::sort(c);
	for (size_t i = 0, j = 0; i < n; i++)
	{
		size_t d = numeric_limits<size_t>::max();
		if (i == c[j])
			d = 0;
		else if (i < c[j])
			d = c[j] - i;
		else // i > c[j]
		{
			d = i - c[j];
			size_t k = j;
			for (; k < c.size() && i > c[k]; k++)
			{
				size_t d1 = i - c[k];
				if (d1 <= d)
					j = k;
				d = min(d, d1);
			}
			if (k < c.size() && c[k] >= i)
			{
				size_t d1 = c[k] - i;
				if (d1 <= d)
					j = k;
				d = min(d, d1);
			}
		}
		distance = max(distance, d);
	}
	return distance;
}
/*
 * https://www.hackerrank.com/challenges/fraudulent-activity-notifications/problem
 * 100%
 */
size_t Range::LiveMedianCalculation(size_t d, vector<size_t> const& data)
{
	size_t count = 0;
	bool odd = d % 2;
	size_t half = d / 2;
	vector<size_t> fifo(data.begin(), data.begin() + d);
	ranges::sort(fifo);
	for (size_t i = d; i < data.size(); i++)
	{
		/* [10, 20, 30, 40, 50], d:3
		 * fifo: [10, 20, 30], data[i]: 40
		 * m: 20
		 *
		 * fifo: [20, 30, 40], data[i]: 50
		 * m: 30
		 */
		double m = odd ? fifo[d / 2] : (double)(fifo[d / 2 - 1] + fifo[d / 2]) / 2l;
		if (data[i] >= 2 * m)
			count++;
		/*
		 * data[i - d] = data[0] = 10
		 * fifo: [20, 20] -> [20, 30, 40]
		 *
		 * data[i - d] = data[1] = 20
		 * fifo: [30, 40] -> [30, 40, 50]
		 */
		fifo.erase(find(fifo.begin(), fifo.end(), data[i - d]));			  // Can't fifo.erase(fifo.begin()); as it was sorted!
		fifo.insert(lower_bound(fifo.begin(), fifo.end(), data[i]), data[i]); // Look for element >= data[i]
	}
	return count;
}
/* https://www.hackerrank.com/challenges/xor-quadruples/problem
 * Time out using conventional 4 for loops due to O(N^3)
 * 100%
 * Given A,B,C,D return number of quadruples which satisfy:
 * W ^ X ^ Y ^ Z > 0
 * 1 <= W <= A
 * 1 <= X <= B
 * 1 <= Y <= C
 * 1 <= Z <= D
 * 1 <= A,B,C,D <= 3000
 * When you count the number of beautiful quadruples, you should consider two quadruples as same if the following are true:
 * They contain same integers.
 * Number of times each integers occur in the quadruple is same.
 * For example [1,1,2,3] and [1,2,1,3] should be considered as same.
 *
 * Split it into two pairs that meet in the middle
 * The sorted quadruple is two pairs, (W, X) and (Y, Z), joined by X ≤ Y. Also:
 * W ⊕ X ⊕ Y ⊕ Z = 0 ⇔ W ⊕ X = Y ⊕ Z
 * So the plan is: for every right pair (Y, Z), count the left pairs (W, X) with X ≤ Y, then subtract those whose XOR equals Y ⊕ Z.
 *
 * Determining the right data type for the variables:
 * 1. The table entries: at most 9 × 10⁶. Every entry of leftPairXORCount and leftPairs counts left pairs (W, X).
 * 	  There can't be more pairs than choices of W times choices of X: A × B ≤ 3,000 × 3,000 = 9 × 10⁶.
 * 	  The real maximum is about half that, because the code only counts W ≤ X: 3,000 × 3,001 / 2 ≈ 4.5 × 10⁶ => C(n + 1, 2)
 * 	  A count can't exceed the number of things being counted, so no entry ever goes above that, even after the running totals.
 * 2. The result: at most about 3.4 × 10¹². The result counts multisets of 4 values, each between 1 and 3,000.

 * There are 3,000⁴ ≈ 8.1 × 10¹³ ordered quadruples.
 * A multiset of 4 different values appears in 4! = 24 orders, but is counted once, so there are roughly 3,000⁴ / 24 ≈ 3.4 × 10¹² multisets.
 * The exact count, including repeated values, is C(3,003, 4) ≈ 3.38 × 10¹².

 * Comparing with the limits of each type:
 * Type		Bytes	Largest value	Table entries (≤ 9 × 10⁶)	Result (≤ 3.4 × 10¹²)
 * uint32_t	4		4.3 × 10⁹		✓							✗ too small
 * uint64_t	8		1.8 × 10¹⁹		✓							✓, with a factor of about 5 million to spare
 */
size_t Range::BeautifulQuadruples(size_t a, size_t b, size_t c, size_t d)
{
	vector<size_t> abcd{ a, b, c, d };
	ranges::sort(abcd); // Sorting the bounds is so that each multiset is counted once.
	vector<size_t> leftPairs(abcd[1] + 1, 0); // Left pairs ending with X. pair# (w,x) 1 <= w <= A, 1 <= x <= B, w <= x. No pair has X above B. the last loop reads row B in their place.
	/*
	bit_ceil(B + 1) − 1 is the largest XOR value up to B.

	B	In binary	bit_width(B)	1 << bit_width(B)	bit_ceil(B)	bit_ceil(B + 1)	Largest XOR
	3	11			2				4					4			4				3
	4	100			3				8					4 ✗			8				7
	5	101			3				8					8			8				7
	8	1000		4				16					8 ✗			16				15

	1 << bit_width(B) and bit_ceil(B + 1) always agree. bit_ceil(B) only differs when B is a power of 2 (4 and 8 here).
	There it's half the size needed: it would allow XORs up to 3 and 7, while the real maxima are 7 and 15.
	*/
	vector<vector<size_t>> leftPairXORCount(abcd[1] + 1, vector<size_t>(bit_ceil(abcd[1] + 1), 0)); // Left pair XOR values ending with X. pair# {w,x} 1 <= w <= A, 1 <= x <= B, w <= x, leftPairXORCount[x][1] = w ^ x. Two numbers below 2ᵏ can't XOR to 2ᵏ or more.
	for (size_t w = 1; w <= abcd[0]; w++)
		for (size_t x = w; x <= abcd[1]; x++) // Starting x at w rather than 1 skips pairs like (2, 1). As a multiset, that's the same as (1, 2), which is already counted.
		{
			leftPairs[x]++; // left pair count ending with x >= w
			leftPairXORCount[x][w ^ x]++; // left xor ending with x >= w
		}
	// The following loops are prefix sums.
	// Create cumulative sum, such that, leftPairs[B] gives number of pair {w,x}, where 1 <= w <= A, "x <= B" and w <= x
	for (size_t i = 1; i < leftPairs.size(); i++)
		leftPairs[i] += leftPairs[i - 1]; // Total left pairs ending with x >= w
	// Create cumulative array, so that, leftPairXORCount[B][x] gives all pairs {w,x}, where "x <= B" and leftPairXORCount[x][1] = w ^ x
	for (size_t x = 1; x < leftPairXORCount.size(); x++)
		for (size_t j = 0; j < leftPairXORCount[x].size(); j++)
			leftPairXORCount[x][j] += leftPairXORCount[x - 1][j]; // It turns each row into a running total down its column. After the loops, leftPairXORCount[x][j] = how many left pairs have X ≤ x (not just X = x) and XOR = j.
	/* Now, what are the possible pairs of [w,x] that we can use together with [y,z] such that w^x^y^z != 0
	 * We can choose from leftPairs[y] pairs of [w,x]. Out of these pairs there are leftPairXORCount[y][i] which, when combined with [y,z], will produce 0.
	 * This means we have a total of leftPairs[y] - leftPairXORCount[y][i] provide non-zero result
	 */
	size_t result = 0;
	for (size_t y = 1; y <= abcd[2]; y++)
		for (size_t z = y; z <= abcd[3]; z++) {
			size_t row = min(abcd[1], y);
			vector<size_t> const& xors = leftPairXORCount[row];
			/*
			y ^ z can be larger than any left pair's XOR. The columns only cover XORs of numbers up to B.
			y goes up to C and z up to D, so y ^ z can be bigger. With [2, 3, 4, 5], (1, 4) has XOR 5, but the columns only go up to 3.
			When y ^ z is beyond the columns, no left pair has that XOR, so its count is just 0:
			*/
			result += leftPairs[row] - ((y ^ z) < xors.size() ? xors[y ^ z] : 0); // XORs above the largest left-pair XOR occur 0 times
		}
	return result;
}
/*
 * https://leetcode.com/problems/trapping-rain-water/
 * 100%
 */
size_t Range::TrapRainWater(vector<size_t> const& walls)
{
	size_t result = 0;
	cout << endl;
	for (size_t i = 0; i < walls.size();)
		if (walls[i] > 0)
		{
			// Cannot use lower_bound as the range is not sorted or properly partitioned.
			vector<size_t>::const_iterator it = ranges::find_if(walls | views::drop(i + 1), [i, &walls](const auto& value)
				{ return value >= walls[i]; }); // Look for element >= walls[i]
			if (it != walls.end())
			{
				size_t j = distance(walls.begin(), it);
				for (size_t k = i + 1; k < j; k++)
					result += walls[i] - walls[k];
				i = j;
			}
			else
			{
				// [4,2,3]
				bool found = false;
				for (size_t h = walls[i] - 1; h > 0 && !found; h--)
				{
					cout << "i: " << i << " Searching for height: " << h << endl;
					vector<size_t>::const_iterator it = ranges::find_if(walls | views::drop(i + 1), [h](const auto& value)
						{ return value >= h; }); // Look for element >= h
					if (it != walls.end())
					{
						size_t j = distance(walls.begin(), it);
						for (size_t k = i + 1; k < j; k++)
						{
							cout << "(i,j,k): (" << i << "," << j << "," << k << ")" << " h: " << h << ", walls[k]: " << walls[k] << endl;
							assert(h >= walls[k]);
							result += h - walls[k];
						}
						i = j;
						found = true;
					}
					else
						cout << "Height " << h << " not found!" << endl;
				}
				if (!found)
					i++;
			}
		}
		else
			i++;
	return result;
}
/*
 * https://leetcode.com/problems/first-missing-positive/
 * 100%
 * Put each number in its right place => A[i] = i+1
 * A[A[i]] = A[i + 1]
 * A[A[i] - 1] = A[i + 1 - 1] = A[i]
 *
	1 2 0
	i:0
	A[0]=1 A[A[i] - 1] = A[1-1] = A[0] = 1 == A[0]
	i:1
	A[1]=2 A[A[i] - 1] = A[2-1] = A[1] = 2  == A[1]


	2 3 0
	i:0
	A[0]=2 A[A[i] - 1] = A[2-1] = A[1] = 3 != A[0]
	swap(data[0], data[1])
	3 2 0
	A[0]=3 A[A[i] - 1] = A[3-1] = A[2] = 0 != A[0]
	swap(data[0], data[2])
	0 2 3
	i:1
	A[1]=2 a[A[i] - 1] = A[2-1] = A[1] = 2 == A[1]
	0 2 3
	i:2
	A[2]=3 a[A[i] - 1] = A[3-1] = A[2] = 3 == A[1]
 */
size_t Range::FirstMissingPositive(vector<long>& data)
{
	for (size_t i = 0; i < data.size(); i++)
		for (; data[i] > 0 && data[i] <= data.size() && data[data[i] - 1] != data[i];)
			swap(data[i], data[data[i] - 1]);
	for (size_t i = 0; i < data.size(); i++)
		if (data[i] != i + 1)
			return i + 1;
	return data.size() + 1;
}
/*
 * https://leetcode.com/problems/trionic-array-i/
 * 100%
 * An array is trionic if there exist indices 0 < p < q < n − 1 such that:
	nums[0...p] is strictly increasing,
	nums[p...q] is strictly decreasing,
	nums[q...n − 1] is strictly increasing.
 */
bool Range::IsTrionic(vector<long> const& data)
{
	size_t p = 0, q = 0, direction = 0;
	bool result = true;
	for (size_t i = 1; i < data.size(); i++)
		if (data[i] > data[i - 1])
		{
			if (!q)
			{
				if (!p)
				{
					result &= direction == 0;
					direction++; // 1: first increasing
				}
				p = i; // p = peak of first increasing sequence.
			}
			else if (direction == 2)
				direction++; // 3: second increasing.
		}
		else if (data[i] < data[i - 1])
		{
			if (!q)
			{
				result &= direction == 1;
				direction++; // 2: First decreasing
			}
			else
				result &= direction == 2;
			q = i;
		}
		else
			result = false;
	return result && p > 0 && q > p && q < data.size() - 1;
}
/*
 * https://leetcode.com/problems/trionic-array-ii/
 * 100%
 * A trionic subarray is a contiguous subarray data[l...r] (with 0 <= l < r < n) for which there exist indices l < p < q < r such that:
	data[l...p] is strictly increasing,
	data[p...q] is strictly decreasing,
	data[q...r] is strictly increasing.
 * Return MAX SUM. Not sum of max sequence.
 *
[0,-2,-1,-3,0,2,-1] : [-2,-1,-3,0,2] = -4
i:1 prev=0,  b=min, a=min, c=min
i:2 prev=-2, a=-2-1=-3, c=min, b=min
i:3 prev=-1, b=-3-3=-6, a=min, c=min
i:4 prev=-3, a=-3+0=-3, c=-6+0=-6, b=min, result=-6
i:5 prev=0,  a=0+2=2, c=-6+2=-4, b=min,   result=-4
i:6 prev=2,  b=2-1=1, a=min, c=min        result:-4

[1,4,2,7] : 14
i:1 prev=1 a=1+4=5, c=min, b=min
i:2 prev=4 b=5+2=7, a=min, c=min
i:3 prev=2 a=2+7=9, c=7+7=14, b=min result=14

[-533,224,-324,251,231,479] : [-324,251,231,479] = 637
i:1 prev=-533 a=-533+224=-309, c=min, b=min
i:2 prev=224  b=-309-324=-633, a=min, c=min
i:3 prev=-324 a=-324+251=-73, c=-633+251=-382, b=min result=-382
i:4 prev=251  b=-73+231=158, a=min, c=min 			 result=-382
i:5 prev=231  a=231+479=710, c=158+479=637, b=min	 result=637

[2,993,-791,-635,-569] : [2,993,-791,-635] = -431
i:1 prev=2    a=995, c=min, b=min
i:2 prev=993  b=995-791=204, a=min c=min
i:3 prev=-791 a=-791-635=-1426, c=204-635=-431, b=min result=-431
i:4 prev=-635 a=-635-569=-1204, c=-431-569=-1000 b=min result=-431
 */
widest_signed_int Range::MaxSumTrionic(vector<long> const& data)
{
	// numeric_limits<widest_signed_int>::min(): -9223372036854775808
	const widest_signed_int INF = -1e18; // XXX: Using numeric_limits<widest_signed_int>::min() here will result in overflow and result will be very large number due to min() + -ve overflowing to large positive numbers. Need a number between lower range of data[i] and numeric_limits<widest_signed_int>::min()
	widest_signed_int result = INF, a = INF, b = INF, c = INF;
	for (size_t i = 1; i < data.size(); i++)
	{
		widest_signed_int a1 = INF, b1 = INF, c1 = INF;
		if (data[i] > data[i - 1])
		{
			// First ascending - either start a new climb using the prev element or add curr to the existing A.
			a1 = max<widest_signed_int>(a, data[i - 1]) + data[i];
			// Second ascending - must come after a descent. It either starts climbing from the valley of B or continues the final climb C.
			c1 = max(b, c) + data[i];
		}
		else if (data[i] < data[i - 1])
			// Descent -  must come after an ascent. It either starts descending from the peak of A or continues an existing descent B.
			b1 = max(a, b) + data[i];
		a = a1;
		b = b1;
		c = c1;
		result = max(result, c);
	}
	return result;
}
/*
 * https://leetcode.com/problems/next-greater-element-ii/
 * 100%
 * The next greater number of a number x is the first greater number to its traversing-order next in the array, which means you could search circularly to find its next greater number. If it doesn't exist, return -1 for this number.
 */
vector<long> Range::NextGreaterElements(vector<long>& nums)
{
	vector<long> result;
	for (size_t i = 0; i < nums.size(); i++)
	{
		vector<long>::iterator it = ranges::find_if(nums | views::drop(1), [&nums](const auto& value)
			{ return value > nums[0]; }); // cannot use upper_bound as nums is not sorted
		result.push_back(it != nums.end() ? *it : -1);
		ranges::rotate(nums, nums.begin() + 1);
	}
	return result;
}
