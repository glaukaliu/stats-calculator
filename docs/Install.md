# Install Guide

This guide explains how to set up and build the project.

---

## Requirements

To build and run the project, you need:

* A **C++ compiler** with support for **C++23**
* [**CMake**](https://cmake.org/) version 3.20 or newer
* **Git** (to clone the repository)

Optional (for documentation):

* [Doxygen](https://www.doxygen.nl/)

---

Follow the steps below to build the project. After building it, you can run and use the project, by following the steps in [User Manual](./UserManual.md)

---

## Building the Project

Clone the repository:
   ```bash
   git clone https://gitlab.mff.cuni.cz/teaching/nprg041/2024-25/svoboda-eng/aliug.git
   cd project
   ```

Configure the build:
```bash
cmake -S . -B build
```

Build the project:
```bash
cmake --build build
```

Finally, you can run the program:
```bash
./build/stats_calc --help
```
(On Windows, use `build\\stats_calc.exe --help`.)

---

## Generating Documentation (Optional)

If you installed Doxygen:

```bash
cd project
doxygen Doxyfile
# Open project/html/index.html
```

