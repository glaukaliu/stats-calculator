# Programming documentation

## Overview
`stats-calc` is a small modular C++ project.  
It uses classes, templates, exceptions, and standard containers.

## Components

### Dataset
- A wrapper for `std::vector<double>`.  
- Has methods to access values, size, and iterators.  
- Has copy and move semantics.
- Implements `swap`.

### CSV Reader
- Loads data from CSV files.  
- Uses exceptions (`DataFormatError`) to show wrong input.  
- Returns data wrapped in `std::shared_ptr<Dataset>`.

### Statistics
- Library of template functions.  
- Implements:
  - **mean**: arithmetic average
  - **median**: middle value
  - **variance**: sample variance  
  - **stdev**: standard deviation  
  - **mode**: most frequent value
- Uses `std::unordered_map`.

### FrequencyTable
- Divides a dataset into bins.  
- Stores bins as `Bucket` structures with lower bound, upper bound, and count.  
- Implements `operator<<` to print the frequency table.

### Regression
- Performs simple linear regression on paired datasets (x, y).  
- Returns a `RegressionResult` with slope, intercept, and R^2 (coefficient of determination).  
- Implements `operator<<` to print results in a human-readable form.

### Hypothesis Tests
- Implements hypothesis testing tools.
- The functions return `std::unique_ptr<HypothesisTest>`.
- **One-sample t-test**: compares sample mean to a hypothesized population mean.  
- **One-sample z-test**: compares sample mean to a known population mean with known standard deviation.  
- **Two-sample Welch t-test**: compares means of two samples.
- **Two-sample z-test**: compares means of two samples when population standard deviations are known.

### Command Line Interface
- Parses arguments to perform the correct operations.
- Has commands for descriptive statistics, histograms, regression, and hypothesis tests.  
- Has a `--help` option.

## Error Handling
- Uses exceptions to report file and input data issues.
- Uses exception `DataFormatError` for CSV parsing problems.  

## Memory
- `std::shared_ptr` in CSV loader.
- `std::unique_ptr` in hypothesis testing.
- Standard containers (`std::vector`, `std::unordered_map`).

## Testing
- Unit tests implemented with Catch2 (amalgamated).
- Run with `ctest`.

