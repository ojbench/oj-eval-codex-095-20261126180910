# Solution

`src.hpp` preserves the supplied public interface. A permutation stores the
source index for each destination. Applying `p` followed by `q` therefore gives
`p.mapping[q.mapping[i]]` at destination `i`. The inverse stores `i` at index
`mapping[i]`.

Permutation application uses a temporary array so writes cannot overwrite
values still needed. A cycle shifts values toward the preceding listed index,
saving its first value to close the cycle. A transposition swaps two values.
Both owning types implement deep copying, ownership transfer, assignment, and
array destruction. Empty cycles and equal-index transpositions are identities.

Permutation operations take O(n) time. Application uses O(n) temporary space;
composition and inversion use O(n) result space. Cycle application takes O(k)
time and O(1) extra space. Conversion to a permutation takes O(n + k) time.
Transposition application takes O(1) time and space.

## Local validation

The supplied sample driver produces the expected output. Randomized tests cover
application, noncommuting composition, inversion, cycle conversion, swaps,
empty inputs, and independent ownership across copies and moves.

```sh
g++ -std=c++11 -Wall -Wextra -Wpedantic -fsanitize=address,undefined \
    -fno-elide-constructors -g -I. tests/test.cpp -o /tmp/problem095_test
/tmp/problem095_test
```

## Submissions

- 879561: Compile Error (0/100). The Git submission endpoint treated the URL
  itself as header source. Added `--code-file` to the client to submit the
  header using the problem's supported `cpp` language.
- 879562: Accepted, 100/100, all ten test points passed, including the five
  memory-management tests. Submitted the unchanged `src.hpp` directly.
  Two of the five allowed attempts were used.
