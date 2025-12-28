# User Manual

## Data Format
- Input data must be in CSV format.
- One numeric column only.
- A header row is required.

Example (`data/sample.csv`):
```
value
1.2
3.4
5.6
```

## Running the Program
You can build the project by following the steps in [Install Guide](./Install.md). Then, run `stats_calc` from the build directory.

Note for Windows users: replace `./stats_calc` with `stats_calc.exe` and use backslashses for paths.

Run the program from inside `build`:
```bash
cd build
./stats_calc --help
```

---

## Commands

### Describe dataset
```bash
./stats_calc --file data.csv --describe
```
**What it does**: Prints basic descriptive statistics (count, mean, median, standard deviation, variance).

**Sample Output**:
```
Count  : 5
Mean   : 3
Median : 3
Stdev  : 1.58114
Var    : 2.5
```

---

### Histogram
```bash
./stats_calc --file data.csv --hist n
```
**What it does**: Splits data into n bins and shows a frequency table.

**Sample Output**:
```
	Interval     N
------------------
[ 1.00, 1.80)     1
[ 1.80, 2.60)     1
[ 2.60, 3.40)     1
[ 3.40, 4.20)     1
[ 4.20, 5.00)     1
```

---

### One-sample t-test
```bash
./stats_calc --file data.csv --ttest x
```
**What it does**: Tests if the mean of the dataset is significantly different from x.

**Sample Output**:
```
One-sample t-test
t      = -2
p-value= 0.0455
```

---

### One-sample z-test
```bash
./stats_calc --file data.csv --ztest x y
```
**What it does**: Tests if the mean differs from x when population standard deviation = y is known.

**Sample Output**:
```
One-sample z-test
z      = -1.5
p-value= 0.1336
```

---

### Two-sample t-test (Welch)
```bash
./stats_calc --file a.csv b.csv --ttest
```
**What it does**: Compares means of two samples with unequal variance.

**Sample Output**:
```
Two-sample t-test (Welch)
t      = 4.0
p-value= 6.33e-05
```

---

### Two-sample z-test
```bash
./stats_calc --file a.csv b.csv --ztest x y
```
**What it does**: Compares means of two samples assuming known population standard deviations.

**Sample Output**:
```
Two-sample z-test
z      = 4.22
p-value= 2.48e-05
```

---

### Regression
```bash
./stats_calc --file x.csv y.csv --regress
```
**What it does**: Fits a linear regression line `y = slope * x + intercept`.

**Sample Output**:
```
y = 2 * x + 1  (R^2 = 1)
```

---

## Running Tests

Tests are written with Catch2. After building with CMake, run:

```bash
cd build
ctest --output-on-failure
```

This runs all automated tests (dataset, statistics, regression, hypothesis tests, etc.).

Output:
```
Test project /path/to/build
	Start 1: AllTests
1/1 Test #1: AllTests .........................   Passed    0.01 sec

100% tests passed, 0 tests failed out of 1
```

