# CSE220 Convolution — Exam Quick Reference

A single reference covering everything we've built: the core Offline 1 classes,
file-reading pattern, and every extra helper method used across the online quizzes
(exponential smoothing, moving averages, step-response recovery, SuperSignal).

---

## 1. Core Classes (Offline 1)

### `DiscreteSignal` — essential methods you'll always need

```python
class DiscreteSignal:
    def __init__(self, start_time, end_time):
        self.start_time = start_time
        self.end_time = end_time
        self.values = [0.0] * (end_time - start_time + 1)   # or self.x = np.zeros(...)

    def times(self):
        return range(self.start_time, self.end_time + 1)

    def get_value_at_time(self, t):
        if t < self.start_time or t > self.end_time:
            return 0.0
        return self.values[t - self.start_time]

    def set_value_at_time(self, t, value):
        if t < self.start_time or t > self.end_time:
            raise ValueError("out of range")
        self.values[t - self.start_time] = value

    def shift(self, k):                 # y[n] = x[n-k]
        new_signal = DiscreteSignal(self.start_time + k, self.end_time + k)
        new_signal.values = list(self.values)
        return new_signal

    def multiply(self, scalar):
        new_signal = DiscreteSignal(self.start_time, self.end_time)
        new_signal.values = [v * scalar for v in self.values]
        return new_signal

    def add(self, other):               # handles different ranges automatically
        start = min(self.start_time, other.start_time)
        end = max(self.end_time, other.end_time)
        result = DiscreteSignal(start, end)
        for t in result.times():
            result.set_value_at_time(t, self.get_value_at_time(t) + other.get_value_at_time(t))
        return result
```

**⚠️ Check your attribute name first!** Some of your class versions use `self.values`,
others use `self.x`. Whichever it is, **always go through `get_value_at_time` /
`set_value_at_time`** in new code you write — never assign the raw array directly
(`signal.values = [...]` fails silently if the real attribute is `signal.x`, and you
get all-zero output with no error).

### `LTISystem` — the convolution engine

```python
class LTISystem:
    def __init__(self, impulse_response):
        self.impulse_response = impulse_response

    def output_range(self, input_signal):
        # nx_min+nh_min to nx_max+nh_max — ranges of x and h simply add
        start = input_signal.start_time + self.impulse_response.start_time
        end = input_signal.end_time + self.impulse_response.end_time
        return (start, end)

    def get_contributions_at_time(self, input_signal, n):
        # y[n] = sum_k x[k] * h[n-k]  -- note: h uses (n - k), NOT k!
        contributions = []
        for k in input_signal.times():
            x_k = input_signal.get_value_at_time(k)
            if abs(x_k) > 1e-10:
                h_val = self.impulse_response.get_value_at_time(n - k)
                contributions.append((k, x_k, h_val, x_k * h_val))
        return contributions

    def output_at_time(self, input_signal, n):
        return sum(p for _, _, _, p in self.get_contributions_at_time(input_signal, n))

    def output(self, input_signal):
        start, end = self.output_range(input_signal)
        result = DiscreteSignal(start, end)
        for n in result.times():
            result.set_value_at_time(n, self.output_at_time(input_signal, n))
        return result

    def get_response_components(self, input_signal):
        # x[k] contributes the component x[k]*h[n-k], as its own shifted signal
        components = []
        for k in input_signal.times():
            x_k = input_signal.get_value_at_time(k)
            if abs(x_k) > 1e-10:
                components.append((k, self.impulse_response.shift(k).multiply(x_k)))
        return components

    def output_by_superposition(self, input_signal):
        start, end = self.output_range(input_signal)
        result = DiscreteSignal(start, end)
        for _, component in self.get_response_components(input_signal):
            result = result.add(component)
        return result
```

**Golden rule to not mix up during exam pressure:** `x` uses index `k` directly.
`h` uses index `(n - k)`. Mixing these up is the #1 source of wrong answers.

---

## 2. Reading Input From File

Every assignment so far uses the same two-line format:
```
start_time end_time
val1 val2 val3 ... valN
```

Generic reader:

```python
def read_signal_from_file(file_path):
    with open(file_path, "r", encoding="utf-8") as f:
        lines = [line.strip() for line in f if line.strip()]

    start_time, end_time = map(int, lines[0].split())
    values = list(map(float, lines[1].split()))

    signal = DiscreteSignal(start_time, end_time)
    for t, value in zip(range(start_time, end_time + 1), values):
        signal.set_value_at_time(t, value)
    return signal
```

- If values are **comma-separated** (seen in the exponential-smoothing online):
  `lines[1].split(",")` instead of `lines[1].split()`.
- If reading directly from **console input** instead of a file (some templates do
  this): replace the file-read with `input().split()` the same way.

---

## 3. Reusable Extra Methods (seen across the onlines)

### (a) Verification helper — `max_absolute_difference`
Used whenever you must show two computation methods agree.
```python
def max_absolute_difference(sig1, sig2):
    start = min(sig1.start_time, sig2.start_time)
    end = max(sig1.end_time, sig2.end_time)
    return max(abs(sig1.get_value_at_time(t) - sig2.get_value_at_time(t))
               for t in range(start, end + 1))
```
A result of `0` or `~1e-16` confirms the two methods match (floating-point noise).

### (b) First difference — `s[n]-s[n-1]` or `x[n]-x[n-1]`
Used to recover an impulse response from a step response, or to compute `Δx[n]`.
```python
def first_difference(signal):
    shifted = signal.shift(1)                # shifted[n] = signal[n-1]
    return signal.add(shifted.multiply(-1))  # signal[n] - signal[n-1]
```
Relies on `get_value_at_time` returning 0 outside range, so edge cases
(`s[-1]=0`, `x[-1]=0`) are handled automatically — no special-casing needed.

### (c) Moving-window impulse responses (unweighted & weighted)
```python
# Unweighted (simple) moving average, window size n
h_unweighted = DiscreteSignal(0, n - 1)
for k in range(n):
    h_unweighted.set_value_at_time(k, 1 / n)

# Weighted moving average: most recent sample gets weight n, oldest gets weight 1
# h[0] carries the LARGEST weight, because k = n (most recent input) multiplies h[0]
normalization = n * (n + 1) / 2
h_weighted = DiscreteSignal(0, n - 1)
for k in range(n):
    h_weighted.set_value_at_time(k, (n - k) / normalization)
```

### (d) Exponential smoothing impulse response
```python
# h[k] = alpha * (1-alpha)^k for k = 0 .. n-1 (n = window size)
h_signal = DiscreteSignal(0, n - 1)
for k in range(n):
    h_signal.set_value_at_time(k, alpha * (1 - alpha) ** k)
```

### (e) Keeping only "full overlap" outputs (moving avg / smoothing tasks)
Full convolution gives edge-affected values too. Only indices `n-1 .. m-1`
(where `m` = length of the price/input list, `n` = window size) are genuine,
fully-overlapping window results:
```python
def run_convolution(h_signal, x_signal, n, m):
    system = LTISystem(h_signal)
    y_full = system.output(x_signal)
    return [y_full.get_value_at_time(t) for t in range(n - 1, m)]
```
This gives exactly `m - n + 1` output values, matching the required output length.

### (f) SuperSignal + `output_super` (linearity / superposition of named signals)
```python
class SuperSignal:
    def __init__(self):
        self.components = []          # list of (coefficient, signal)

    def add(self, signal, coefficient=1.0):
        self.components.append((coefficient, signal))


# New method on LTI_System:
def output_super(self, super_signal):
    start, end = self.output_range(super_signal.components[0][1])
    result = DiscreteSignal(start, end)   # zero signal covering the range
    for coefficient, signal in super_signal.components:
        scaled = signal.multiply(coefficient)
        result = result.add(self.output_by_superposition(scaled))
    return result
```
Works because convolution is **linear**: `T{c1x1 + c2x2} = c1*T{x1} + c2*T{x2}`.
Each named component is convolved separately (scaled first), then the outputs
are added — mathematically identical to convolving the combined signal directly.

---

## 4. Step-Response Recovery Identity (for reference)

```
h[n] = s[n] - s[n-1]              (s[-1] = 0)
Δx[n] = x[n] - x[n-1]             (x[-1] = 0)
y[n] = (Δx * s)[n] = (x * h)[n]   — both give the same y[n]
```
Use `first_difference()` (section 3b) for both `h` and `Δx`, then convolve with
`LTISystem(s).output(delta_x)` and cross-check with `LTISystem(h).output(x)`.

---

## 5. Common Mistakes to Avoid Under Time Pressure

1. **`h[n-k]` vs `h[k]`** — always the recent input index minus current loop
   variable, never just `k`.
2. **Wrong attribute name** — confirm whether your class stores samples in
   `self.values` or `self.x` before writing new code; use `get_value_at_time`/
   `set_value_at_time` instead of touching the array directly.
3. **Forgetting to trim edge outputs** — moving-average/smoothing tasks want only
   the full-overlap range (`n-1` to `m-1`), not the entire convolution output.
4. **Not normalizing weights** — weighted moving average weights must sum to 1;
   divide by `n(n+1)/2` for the `n, n-1, ..., 1` weighting scheme.
5. **Off-by-one in file line counts** — the value count on line 2 must equal
   `end_time - start_time + 1`; a mismatch throws a silent wrong-length error.
