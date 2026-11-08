# Quick Reference: Knuth-Morris-Pratt (KMP) Algorithm

Below are compact notes and short examples for the Knuth-Morris-Pratt (KMP) Algorithm in C++.

---

# 1. KMP Algorithm

**Knuth-Morris-Pratt (KMP)** is an efficient string matching algorithm used to find occurrences of a pattern inside a text.

**Headers:**

```cpp
#include <iostream>
#include <vector>
#include <string>
```

**Idea:**

1. Preprocess the pattern.
2. Build an LPS (Longest Prefix Suffix) array.
3. Compare the pattern with the text.
4. When a mismatch occurs, use LPS to skip unnecessary comparisons.
5. Continue searching without moving backward in the text.

**Complexity:**

- Preprocessing: O(m)
- Searching: O(n)
- Total Time: O(n + m)
- Extra Space: O(m)

Where:

```text
n = Length of text
m = Length of pattern
```

**Properties:**

- Uses prefix and suffix information.
- Avoids unnecessary comparisons.
- Does not use hashing.
- Guarantees O(n + m) time.
- Finds overlapping occurrences.

---

# 2. Basic Pattern Matching

Example:

```text
Text:    "ababcabc"
Pattern: "abc"
```

Possible matches:

```text
Text:    a b a b c a b c
Pattern:     a b c
             ^ ^ ^
             MATCH
```

Output:

```text
Pattern found at index 2
Pattern found at index 5
```

A naive algorithm compares the pattern at every possible position.

KMP improves this by remembering information about previously matched characters.

---

# 3. Prefix and Suffix

A **prefix** is a substring that starts at the beginning.

A **suffix** is a substring that ends at the end.

Example:

```text
String = "ababa"
```

Proper prefixes:

```text
""
"a"
"ab"
"aba"
"abab"
```

Proper suffixes:

```text
""
"a"
"ba"
"aba"
"baba"
```

The longest proper prefix that is also a suffix:

```text
"aba"
```

Length:

```text
3
```

**Important:** A proper prefix or suffix cannot be the entire string.

---

# 4. LPS Array

**LPS** stands for **Longest Proper Prefix which is also a Suffix**.

For each position `i`:

```text
lps[i] = Length of the longest proper prefix
         that is also a suffix of pattern[0...i]
```

Example:

```text
Pattern: a b a b a c a

Index:   0 1 2 3 4 5 6

LPS:     0 0 1 2 3 0 1
```

Explanation:

| Substring | Longest Prefix = Suffix | LPS |
|---|---|---|
| a | None | 0 |
| ab | None | 0 |
| aba | a | 1 |
| abab | ab | 2 |
| ababa | aba | 3 |
| ababac | None | 0 |
| ababaca | a | 1 |

**Important:**

```text
LPS helps us decide where to continue after a mismatch.
```

---

# 5. Build LPS Array

We use two variables:

```cpp
int len = 0;
int i = 1;
```

Where:

```text
len = Length of current matching prefix

i = Current position in pattern
```

### Code

```cpp
vector<int> buildLPS(const string& pattern) {

    int m = pattern.size();

    vector<int> lps(m, 0);

    int len = 0;
    int i = 1;

    while (i < m) {

        if (pattern[i] == pattern[len]) {

            len++;
            lps[i] = len;
            i++;

        }
        else {

            if (len != 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}
```

**Complexity:** O(m)

---

# 6. How LPS Works

Example:

```text
Pattern = "ababaca"
```

Initial:

```text
Index:   0 1 2 3 4 5 6
Pattern: a b a b a c a
LPS:     0 0 0 0 0 0 0
```

### Step 1

Compare:

```text
pattern[1] = b
pattern[0] = a
```

Mismatch:

```text
lps[1] = 0
```

### Step 2

Compare:

```text
pattern[2] = a
pattern[0] = a
```

Match:

```text
len = 1
lps[2] = 1
```

### Step 3

Compare:

```text
pattern[3] = b
pattern[1] = b
```

Match:

```text
len = 2
lps[3] = 2
```

### Step 4

Compare:

```text
pattern[4] = a
pattern[2] = a
```

Match:

```text
len = 3
lps[4] = 3
```

### Step 5

Compare:

```text
pattern[5] = c
pattern[3] = b
```

Mismatch.

Use:

```cpp
len = lps[len - 1];
```

Now:

```text
len = lps[2] = 1
```

Compare again:

```text
pattern[5] = c
pattern[1] = b
```

Mismatch again.

```text
len = lps[0] = 0
```

Therefore:

```text
lps[5] = 0
```

### Step 6

Compare:

```text
pattern[6] = a
pattern[0] = a
```

Match:

```text
lps[6] = 1
```

Final result:

```text
Pattern: a b a b a c a

LPS:     0 0 1 2 3 0 1
```

---

# 7. KMP Search

After building the LPS array, we search for the pattern in the text.

We use two pointers:

```cpp
int i = 0;
int j = 0;
```

Where:

```text
i = Current position in text

j = Current position in pattern
```

### Rules

If characters match:

```cpp
i++;
j++;
```

If the entire pattern matches:

```cpp
result.push_back(i - j);
j = lps[j - 1];
```

If mismatch occurs and `j > 0`:

```cpp
j = lps[j - 1];
```

Otherwise:

```cpp
i++;
```

**Important:** KMP does not move `i` backward.

---

# 8. KMP Search Implementation

```cpp
vector<int> KMP(const string& text, const string& pattern) {

    int n = text.size();
    int m = pattern.size();

    vector<int> result;

    if (m == 0 || m > n) {
        return result;
    }

    vector<int> lps = buildLPS(pattern);

    int i = 0;
    int j = 0;

    while (i < n) {

        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {

            result.push_back(i - j);

            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j]) {

            if (j != 0) {
                j = lps[j - 1];
            }
            else {
                i++;
            }
        }
    }

    return result;
}
```

**Complexity:** O(n + m), including LPS preprocessing.

---

# 9. Complete KMP Implementation

```cpp
#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<int> buildLPS(const string& pattern) {

    int m = pattern.size();

    vector<int> lps(m, 0);

    int len = 0;
    int i = 1;

    while (i < m) {

        if (pattern[i] == pattern[len]) {

            len++;
            lps[i] = len;
            i++;

        }
        else {

            if (len != 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}

vector<int> KMP(const string& text, const string& pattern) {

    int n = text.size();
    int m = pattern.size();

    vector<int> result;

    if (m == 0 || m > n) {
        return result;
    }

    vector<int> lps = buildLPS(pattern);

    int i = 0;
    int j = 0;

    while (i < n) {

        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {

            result.push_back(i - j);

            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j]) {

            if (j != 0) {
                j = lps[j - 1];
            }
            else {
                i++;
            }
        }
    }

    return result;
}

int main() {

    string text = "ababcabc";
    string pattern = "abc";

    vector<int> positions = KMP(text, pattern);

    for (int index : positions) {
        cout << index << " ";
    }

    // Output: 2 5

    return 0;
}
```

---

# 10. How KMP Search Works

Example:

```text
Text = "abababac"
Pattern = "ababac"
```

LPS:

```text
Pattern: a b a b a c

LPS:     0 0 1 2 3 0
```

### Step 1: Compare Characters

```text
Text:    a b a b a b a c
Pattern: a b a b a c
         ^ ^ ^ ^ ^
```

First five characters match.

Then:

```text
Text[5] = b
Pattern[5] = c
```

Mismatch.

### Step 2: Use LPS

Instead of restarting from the beginning:

```cpp
j = lps[j - 1];
```

```text
j = lps[4] = 3
```

Now compare:

```text
Text[5] = b
Pattern[3] = b
```

Match.

Continue comparing:

```text
Text:    a b a b a b a c
Pattern:     a b a b a c
             ^ ^ ^ ^ ^ ^
```

All characters match.

### Result

```text
Pattern found at index 2
```

KMP avoids comparing previously matched characters again.

---

# 11. Overlapping Matches

KMP can find overlapping occurrences.

Example:

```text
Text = "aaaaa"
Pattern = "aaa"
```

Matches:

```text
aaaaa
aaa
 aaa
  aaa
```

Positions:

```text
0 1 2
```

Example:

```cpp
string text = "aaaaa";
string pattern = "aaa";

vector<int> result = KMP(text, pattern);

for (int x : result) {
    cout << x << " ";
}

// Output: 0 1 2
```

This works because after finding a match:

```cpp
j = lps[j - 1];
```

We reuse the longest matching prefix.

---

# 12. Prefix Function

The **Prefix Function**, often written as `pi[]`, is another name for the same concept as the LPS array.

```text
pi[i] = Length of the longest proper prefix
        that is also a suffix of s[0...i]
```

Example:

```text
String: a b a b a c a

pi:     0 0 1 2 3 0 1
```

### Prefix Function Implementation

```cpp
vector<int> prefixFunction(const string& s) {

    int n = s.size();

    vector<int> pi(n, 0);

    for (int i = 1; i < n; i++) {

        int j = pi[i - 1];

        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }

        if (s[i] == s[j]) {
            j++;
        }

        pi[i] = j;
    }

    return pi;
}
```

**Complexity:** O(n)

**Note:** LPS and Prefix Function represent the same information.

---

# 13. KMP vs Naive String Matching

### Naive Algorithm

```cpp
vector<int> naiveSearch(const string& text, const string& pattern) {

    vector<int> result;

    int n = text.size();
    int m = pattern.size();

    if (m == 0 || m > n) {
        return result;
    }

    for (int i = 0; i <= n - m; i++) {

        bool match = true;

        for (int j = 0; j < m; j++) {

            if (text[i + j] != pattern[j]) {
                match = false;
                break;
            }
        }

        if (match) {
            result.push_back(i);
        }
    }

    return result;
}
```

**Worst Case:** O(nm)

### KMP

Uses LPS to avoid repeating comparisons.

**Worst Case:** O(n + m)

| Feature | Naive Search | KMP |
|---|---|---|
| Main Idea | Compare every position | Use LPS |
| Preprocessing | None | O(m) |
| Worst Time | O(nm) | O(n + m) |
| Extra Space | O(1) | O(m) |
| Handles Overlaps | Yes | Yes |
| Uses Hashing | No | No |

---

# 14. KMP vs Rabin-Karp

Both algorithms are used for string pattern matching.

| Feature | KMP | Rabin-Karp |
|---|---|---|
| Main Idea | Prefix/Suffix | Rolling Hash |
| Preprocessing | LPS Array | Pattern Hash |
| Expected Time | O(n + m) | O(n + m) |
| Worst Time | O(n + m) | O(nm) |
| Extra Space | O(m) | O(1) |
| Hash Collisions | No | Yes |
| Multiple Patterns | Requires adaptation | Hashing can help |

**Important:**

- KMP guarantees linear time.
- Rabin-Karp uses hash values.
- KMP does not have hash collisions.
- Rabin-Karp verifies characters when hashes match.

---

# 15. Time Complexity

Let:

```text
n = Text length
m = Pattern length
```

### Build LPS

```text
O(m)
```

### Search Pattern

```text
O(n)
```

### Total

```text
O(n + m)
```

### Complexity Table

| Operation | Complexity |
|---|---|
| Build LPS | O(m) |
| Search | O(n) |
| Total | O(n + m) |
| Extra Space | O(m) |

**Important:** The result vector requires additional O(k) space for k matches.

---

# 16. Common Mistakes

### Mistake 1: Resetting j to Zero

Incorrect:

```cpp
j = 0;
```

After a mismatch, this may repeat unnecessary comparisons.

Correct:

```cpp
j = lps[j - 1];
```

### Mistake 2: Moving i Backward

KMP never moves the text pointer backward.

Incorrect:

```cpp
i--;
```

Correct:

```cpp
j = lps[j - 1];
```

### Mistake 3: Forgetting Overlapping Matches

Incorrect:

```cpp
j = 0;
```

After finding a complete match.

Correct:

```cpp
j = lps[j - 1];
```

This allows overlapping matches.

### Mistake 4: Empty Pattern

Always check:

```cpp
if (pattern.empty()) {
    return {};
}
```

This implementation treats an empty pattern as having no matches.

---

# 17. Quick Cheat Sheet

## Build LPS

```cpp
vector<int> buildLPS(const string& p) {

    int m = p.size();

    vector<int> lps(m, 0);

    int len = 0;

    for (int i = 1; i < m;) {

        if (p[i] == p[len]) {
            lps[i++] = ++len;
        }
        else if (len > 0) {
            len = lps[len - 1];
        }
        else {
            lps[i++] = 0;
        }
    }

    return lps;
}
```

## KMP Search

```cpp
vector<int> KMP(const string& text, const string& pattern) {

    vector<int> result;

    if (pattern.empty() || pattern.size() > text.size()) {
        return result;
    }

    vector<int> lps = buildLPS(pattern);

    int i = 0;
    int j = 0;

    int n = text.size();
    int m = pattern.size();

    while (i < n) {

        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            result.push_back(i - j);
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j]) {

            if (j > 0) {
                j = lps[j - 1];
            }
            else {
                i++;
            }
        }
    }

    return result;
}
```

## Usage

```cpp
string text = "ababcabc";
string pattern = "abc";

vector<int> positions = KMP(text, pattern);

// Output: 2 5
```

---

# 18. Remember

```text
KMP ALGORITHM:

1. Build LPS array
2. Compare text and pattern
3. If match -> i++, j++
4. If mismatch -> use LPS
5. If full match -> save position
6. Continue searching
```

```text
LPS:

Longest Proper Prefix
which is also a Suffix
```

```text
POINTERS:

i -> Text index

j -> Pattern index

len -> Current prefix length
```

```text
MATCH:

text[i] == pattern[j]

i++
j++
```

```text
MISMATCH:

If j > 0:

j = lps[j - 1]

Otherwise:

i++
```

```text
FULL MATCH:

j == m

Save index:

i - j

Continue:

j = lps[j - 1]
```

```text
COMPLEXITY:

Build LPS: O(m)

Search:    O(n)

Total:     O(n + m)

Space:     O(m)
```

---

# Final Summary

| Algorithm | Main Idea | Worst Time |
|---|---|---|
| Naive Search | Compare every position | O(nm) |
| Rabin-Karp | Rolling Hash | O(nm) |
| KMP | LPS Array | O(n + m) |

**Key Difference:**

- **Naive Search:** Repeats character comparisons.
- **Rabin-Karp:** Compares hash values.
- **KMP:** Uses prefix and suffix information to skip unnecessary comparisons.

**Most Important Functions:**

```cpp
buildLPS(pattern);

KMP(text, pattern);
```

**Most Important Line:**

```cpp
j = lps[j - 1];
```

This line allows KMP to reuse previous matches instead of starting from the beginning.