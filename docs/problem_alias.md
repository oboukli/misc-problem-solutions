# Problem list

## Differences from popular versions

The API tends to be different in favor of being more idiomatic to modern C++;
for example many functions take in iterators or ranges as opposed to STL
vectors.

Names and titles follow those of STL and Wikipedia.

Some problems may have been, partially or completely renamed; for example,
"Search a 2D Matrix" is renamed to "Search Matrix".

Input runtime constraints are generally not enforced. Notable examples include
empty input containers not being supported, while wider value ranges might be.
In general, there is no constraint on value range (e.g. of an `int`) other than
that of the holding data type itself.

The differences might have compatibility and performance implications. It is not
a goal of this work to pass external tests or to compete against external
benchmarks.

## List of problems

### Algorithms, data structures, and patterns

| Name                                                                         |
| ---                                                                          |
| Breadth-First Search                                                         |
| Depth-First Search                                                           |
| Factorial                                                                    |
| Forward List                                                                 |
| Greatest Common Divisor                                                      |
| Integer division ceiling                                                     |
| List Bidirectional Iterator                                                  |
| Primality Test                                                               |
| Tower of Hanoi                                                               |
| Wait-free (lock-free) SWMR append buffer                                     |

### LeetCode problems

| Local name                        | LeetCode name                            |
| ---                               | ---                                      |
| Add Two Numbers                   | 2. Add Two Numbers                       |
| Balanced Binary Tree              | 110. Balanced Binary Tree                |
| Best Time to Buy And Sell Stock   | 121. Best Time to Buy and Sell Stock     |
| Binary Search                     | 704. Binary Search                       |
| Concatenation of Array            | 1929. Concatenation of Array             |
| Container with Most Water         | 11. Container With Most Water            |
| Contains Duplicate                | 217. Contains Duplicate                  |
| Daily Temperatures                | 739. Daily Temperatures                  |
| Diameter of Binary Tree           | 543. Diameter of Binary Tree             |
| Encode and Decode Strings         | 271. Encode and Decode Strings           |
| Evaluate Reverse Polish Notation  | 150. Evaluate Reverse Polish Notation    |
| Fibonacci Sequence                | 2648. Generate Fibonacci Sequence        |
| First Missing Positive            | 41. First Missing Positive               |
| Fizz Buzz                         | 412. Fizz Buzz                           |
| Forward List Cycle                | 141. Linked List Cycle                   |
| Group Anagrams                    | 49. Group Anagrams                       |
| Hamming Weight                    | 191. Number of 1 Bits                    |
| House Robber                      | 198. House Robber                        |
| Invert Binary Tree                | 226. Invert Binary Tree                  |
| Isomorphic Strings                | 205. Isomorphic Strings                  |
| Koko Eating Bananas               | 875. Koko Eating Bananas                 |
| Last Stone Weight                 | 1046. Last Stone Weight                  |
| Least Recently Used (LRU) Cache   | 146. LRU Cache                           |
| Linked List                       | 707. Design Linked List                  |
| Longest Consecutive Sequence      | 128. Longest Consecutive Sequence        |
| Longest Substring without Repeating Characters | 3. Longest Substring Without Repeating Characters |
| Maximum Subarray                  | 53. Maximum Subarray                     |
| Meeting Rooms                     | 252. Meeting Rooms                       |
| Meeting Rooms II                  | 253. Meeting Rooms II                    |
| Min Stack                         | 155. Min Stack                           |
| Minimum in Rotated Sorted Array   | 153. Find Minimum in Rotated Sorted Array|
| Missing Number                    | 268. Missing Number                      |
| Move Zeroes                       | 283. Move Zeroes                         |
| Nth Fibonacci Number              | 509. Fibonacci Number                    |
| Number of Ships in a Rectangle    | 1233. Number of Ships in a Rectangle     |
| Palindrome                        | 125. Valid Palindrome                    |
| Palindromic Number                | 9. Palindrome Number                     |
| Permutation in String             | 567. Permutation in String               |
| Product of Array Except Self      | 238. Product of Array Except Self        |
| Range Bitwise AND                 | 201. Bitwise AND of Numbers Range        |
| Reverse Forward List              | 206. Reverse Linked List                 |
| Search Matrix                     | 74. Search a 2D Matrix                   |
| Set Matrix Zeroes                 | 73. Set Matrix Zeroes                    |
| Single Number                     | 136. Single Number                       |
| Squares of a Sorted Array         | 977. Squares of a Sorted Array           |
| Subsets                           | 78. Subsets                              |
| Sums of Subarrays of Length K     | 2461. Maximum Sum of Distinct Subarrays With Length K |
| Three Sum (3SUM)                  | 15. 3Sum                                 |
| Top K Frequent Elements           | 347. Top K Frequent Elements             |
| Trapping Rainwater                | 42. Trapping Rain Water                  |
| Trie                              | 208. Implement Trie (Prefix Tree)        |
| Two Sum                           | 1. Two Sum                               |
| Two Sum II                        | 167. Two Sum II - Input Array Is Sorted  |
| Two-pass Boyer-Moore Majority     | 169. Majority Element                    |
| Valid Anagram                     | 242. Valid Anagram                       |
| Valid Parentheses                 | 20. Valid Parentheses                    |
| Valid Sudoku                      | 36. Valid Sudoku                         |
| (Sorting)                         | 912. Sort an Array                       |

### Project Euler

| Local name                        | Project Euler                            |
| ---                               | ---                                      |
| Multiples of Three or Five        | 1. Multiples of 3 or 5                   |

### Sorting

| Local name                        |
| ---                               |
| Bubble Sort                       |
| Insertion Sort                    |
| Quicksort                         |

> [!NOTE]
> All sorting algorithms with $O(n \log n)$ time complexity satisfy LeetCode
> problem Sort an Array (912).
