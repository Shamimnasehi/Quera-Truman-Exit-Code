# Quera – Truman's Exit Code (کد خروج ترومن)

[English](#english) | [فارسی](#فارسی)

---

## English

### Problem

Truman has two tapes of digits: the first has `n` digits and the second has `m`. He must build a code of **exactly `k` digits**:

- He picks some digits from each tape without changing their order.
- He interleaves the picked digits, keeping the relative order of the digits from each tape.

Find the **largest** possible code.

**Input**
- Line 1: `n` and `m`
- Line 2: the `n` digits of the first tape
- Line 3: the `m` digits of the second tape
- Line 4: `k`

Constraints: `1 ≤ n, m ≤ 500`, `1 ≤ k ≤ n + m`.

**Output**
- The largest number with exactly `k` digits.

**Limits:** 1 s, 256 MB.

### Example

Input:
```
3 3
3 4 6
5 9 2
5
```
Output:
```
93462
```
Take `3 4 6` from the first tape and `9 2` from the second, then interleave them into `9 3 4 6 2`.

### Solution idea

Try every split: `i` digits from the first tape and `k − i` from the second.

1. **Best subsequence of a fixed length** (monotonic stack): scan the digits. While the top of the stack is smaller than the current digit and digits can still be dropped, pop it. This gives the lexicographically largest subsequence of that length.
2. **Best interleaving of two sequences**: at each step, take the next digit from the sequence whose remaining suffix is lexicographically larger. If one suffix is a prefix of the other, take from the longer one. Suffixes are compared in `O(1)` with a precomputed longest-common-prefix (LCP) table.
3. All candidates have length `k`, so comparing them as strings is the same as comparing them as numbers. Keep the largest.

### Complexity

There are at most `min(n, m) + 1` splits, and each merge builds an `O(n · m)` LCP table.

- Time: `O(min(n, m) · n · m)`
- Memory: `O(n · m)`

### Build and run

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```

---

## فارسی

[English](#english)

### صورت مسئله

ترومن دو نوار رقم دارد: نوار اول `n` رقم دارد و نوار دوم `m` رقم. او باید کدی با **دقیقاً `k` رقم** بسازد:

- از هر نوار تعدادی رقم انتخاب می‌کند، بدون اینکه ترتیبشان را عوض کند.
- رقم‌های انتخاب‌شده را درهم می‌آمیزد، طوری که ترتیب نسبی رقم‌های هر نوار حفظ شود.

**بزرگ‌ترین** کد ممکن را پیدا کنید.

**ورودی**
- خط اول: `n` و `m`
- خط دوم: `n` رقم نوار اول
- خط سوم: `m` رقم نوار دوم
- خط چهارم: `k`

محدودیت‌ها: `1 ≤ n, m ≤ 500` و `1 ≤ k ≤ n + m`.

**خروجی**
- بزرگ‌ترین عدد با دقیقاً `k` رقم.

**محدودیت‌ها:** ۱ ثانیه، ۲۵۶ مگابایت.

### مثال

ورودی:
```
3 3
3 4 6
5 9 2
5
```
خروجی:
```
93462
```
از نوار اول `3 4 6` و از نوار دوم `9 2` را برمی‌داریم و آن‌ها را به شکل `9 3 4 6 2` درهم می‌آمیزیم.

### ایده‌ی حل

همه‌ی تقسیم‌ها را امتحان می‌کنیم: `i` رقم از نوار اول و `k − i` رقم از نوار دوم.

۱. **بهترین زیردنباله با طول ثابت** (پشته‌ی یکنوا): رقم‌ها را پیمایش می‌کنیم. تا وقتی بالای پشته از رقم فعلی کوچک‌تر است و هنوز اجازه‌ی حذف داریم، آن را pop می‌کنیم. نتیجه بزرگ‌ترین زیردنباله (از نظر لغت‌نامه‌ای) با آن طول است.

۲. **بهترین درهم‌آمیزی دو دنباله**: در هر قدم، رقم بعدی را از دنباله‌ای برمی‌داریم که پسوند باقی‌مانده‌اش از نظر لغت‌نامه‌ای بزرگ‌تر است. اگر یک پسوند پیشوندِ دیگری باشد، از دنباله‌ی بلندتر برمی‌داریم. پسوندها با یک جدول از پیش محاسبه‌شده‌ی طولانی‌ترین پیشوند مشترک (LCP) در `O(1)` مقایسه می‌شوند.

۳. طول همه‌ی کاندیداها `k` است، پس مقایسه‌شان به‌صورت رشته همان مقایسه‌ی عددی است. بزرگ‌ترین را نگه می‌داریم.

### پیچیدگی

حداکثر `min(n, m) + 1` تقسیم داریم و هر درهم‌آمیزی یک جدول LCP با اندازه‌ی `O(n · m)` می‌سازد.

- زمان: `O(min(n, m) · n · m)`
- حافظه: `O(n · m)`

### کامپایل و اجرا

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```
