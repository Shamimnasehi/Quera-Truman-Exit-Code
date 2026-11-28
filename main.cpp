/*
 * Quera - "Truman's Exit Code" (کد خروج ترومن)
 *
 * Problem: two sequences of digits a (length n) and b (length m). Pick some
 * digits from each (keeping their order) and interleave them (keeping the
 * relative order of each sequence) to form the largest number with exactly
 * k digits.
 *
 * Idea:
 *   Try every split: take `fromA` digits from a and k - fromA digits from b.
 *   1. Best subsequence of fixed length from one sequence: monotonic stack.
 *      While the stack top is smaller than the current digit and we may still
 *      drop digits, pop it. This gives the lexicographically largest
 *      subsequence of that length.
 *   2. Best interleaving of two sequences: at each step take from the sequence
 *      whose remaining suffix is lexicographically larger. Suffixes are compared
 *      in O(1) using a precomputed longest-common-prefix table.
 *   All candidates have length k, so comparing them as strings is the same as
 *   comparing them as numbers; keep the largest.
 *
 * Complexity:
 *   There are at most min(n, m) + 1 splits, and each merge costs O(n * m) for
 *   the LCP table, so time is O(min(n, m) * n * m) (in practice a few times
 *   1e7 cheap operations for n = m = 500), plus O((n + m) * k) for the stacks.
 *   Memory: O(n * m) for the LCP table.
 */

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

using namespace std;

using Digits = vector<int>;

struct Input {
    Digits first;
    Digits second;
    int codeLength;
};

Digits readDigits(int count) {
    Digits digits(count);
    for (int& digit : digits) scanf("%d", &digit);
    return digits;
}

Input readInput() {
    int n, m;
    scanf("%d %d", &n, &m);
    Input input;
    input.first = readDigits(n);
    input.second = readDigits(m);
    scanf("%d", &input.codeLength);
    return input;
}

// Lexicographically largest subsequence of `digits` with exactly `length` digits.
Digits largestSubsequence(const Digits& digits, int length) {
    Digits stack;
    int canDrop = int(digits.size()) - length;
    for (int digit : digits) {
        while (!stack.empty() && canDrop > 0 && stack.back() < digit) {
            stack.pop_back();
            canDrop--;
        }
        stack.push_back(digit);
    }
    // Leftover drops (non-increasing tail) are removed from the end.
    stack.resize(length);
    return stack;
}

// Largest interleaving of a and b. `lcp` is a reusable buffer; lcp[i][j] is the
// length of the common prefix of a[i..] and b[j..]. `short` is enough (<= 500)
// and keeps the table cache-friendly.
string largestMerge(const Digits& a, const Digits& b, vector<short>& lcp) {
    int p = a.size(), q = b.size();
    int stride = q + 1;
    lcp.assign((p + 1) * stride, 0);
    for (int i = p - 1; i >= 0; i--)
        for (int j = q - 1; j >= 0; j--)
            if (a[i] == b[j]) lcp[i * stride + j] = lcp[(i + 1) * stride + (j + 1)] + 1;

    string merged;
    merged.reserve(p + q);
    int i = 0, j = 0;
    while (i < p || j < q) {
        bool takeFromA;
        if (i == p) {
            takeFromA = false;
        } else if (j == q) {
            takeFromA = true;
        } else {
            // Compare suffixes a[i..] and b[j..]. If one is a prefix of the
            // other, the longer one wins: it keeps more digits available.
            int common = lcp[i * stride + j];
            if (i + common == p) takeFromA = false;
            else if (j + common == q) takeFromA = true;
            else takeFromA = a[i + common] > b[j + common];
        }
        merged += char('0' + (takeFromA ? a[i++] : b[j++]));
    }
    return merged;
}

string largestCode(const Input& input) {
    int n = input.first.size(), m = input.second.size(), k = input.codeLength;
    vector<short> lcpBuffer;
    string best;
    for (int fromFirst = max(0, k - m); fromFirst <= min(k, n); fromFirst++) {
        string candidate = largestMerge(largestSubsequence(input.first, fromFirst),
                                        largestSubsequence(input.second, k - fromFirst),
                                        lcpBuffer);
        // Same length k, so string order equals numeric order.
        if (candidate > best) best = candidate;
    }
    return best;
}

int main() {
    Input input = readInput();
    printf("%s\n", largestCode(input).c_str());
    return 0;
}
