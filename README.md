    # Student Grade Management System (V2.0)
     
    ## Project Overview
     
    The **Student Grade Management System** is a C++17 console application developed across multiple assignment milestones to manage student homework and exam grades, calculate final scores, classify students by performance, and analyze how different C++ data structures and memory strategies scale on large datasets.
     
    ### Main Functionality
    - **Manual and Random Data Entry**: Add student records interactively or generate randomized test students in memory.
    - **File I/O & Large Dataset Generation**: Read student records from formatted text files (`kursiokai.txt`, `students_1000.txt`, etc.) and generate datasets from 1,000 up to 10,000,000 records.
    - **Final Grade Calculation**: Compute final grades using either homework **average** or **median**:
      `Final Grade = 0.4 * Homework (Average or Median) + 0.6 * Exam`
    - **Student Separation & Benchmarking**: Partition students into two groups (`< 5.0` and `>= 5.0`) using three different strategies across both `std::vector` and `std::list`, measuring separation and file-writing durations with `std::chrono`.
    - **Object-Oriented Design (V1.2–V2.0)**:
      - Abstract base class `Human` with pure virtual `print()` and derived `Student` class.
      - Explicit Rule of Three (copy constructor, copy assignment operator, destructor).
      - Overloaded stream insertion (`<<`) and extraction (`>>`) operators supporting console and file streams.
      - Standalone unit test suite (`student_tests`) integrated with CMake/CTest and Doxygen HTML documentation.
     
    ### Technologies and Build Tools
    - **Language**: C++17
    - **Build System**: CMake (minimum 3.12) & CTest (`Makefile` also included for Unix builds)
    - **Compiler Tested**: `g++` (`-std=c++17 -O2 -Wall -Wextra`)
    - **Documentation**: Doxygen (`Doxyfile` -> `html/index.html`)
     
    ---
     
    ## Project Structure
     
    ```text
    .
    ├── CMakeLists.txt          # CMake build & CTest configuration (app + unit tests)
    ├── Makefile                # Alternative Unix Makefile for main executable
    ├── Doxyfile                # Doxygen configuration for generating HTML docs
    ├── README.md               # Project overview, version history, instructions & results
    ├── Human.h / Human.cpp     # Abstract base class Human
    ├── Student.h / Student.cpp # Derived Student class, Rule of Three, << and >> operators
    ├── Calculation.h / Calculation.cpp   # Average, median, and alphabetical sorting helpers
    ├── functions.h / .cpp      # File I/O, dataset generator, 3 separation strategies, benchmarks
    ├── main.cpp                # Interactive CLI menu (Options 1–8)
    ├── tests/
    │   └── test_student.cpp    # Unit test suite for Human, Student, calculations & strategies
    └── students_1000.txt       # Sample 1,000-student dataset
    ```

    ---
     
    ## Build and Usage Instructions
     
    ### Prerequisites
    - A C++17-compatible compiler (`g++`, `clang++`, or MSVC)
    - **CMake** (3.12 or newer) and **CTest** (bundled with CMake)
    - **Doxygen** (required only for generating the HTML class documentation)
     
    ### 1. Configure and Build with CMake
    Run the following commands from the root directory of the repository:
     
    ```bash
    cmake -B build
    cmake --build build
    ```
     
    This compiles both targets:
    - `build/student_grade_sys` — the main interactive application
    - `build/student_tests` — the standalone unit test executable
     
    ### 2. Run the Main Application
    Run the application from the repository root so it can access `students_1000.txt` directly:
     
    ```bash
    ./build/student_grade_sys
    ```
     
    Menu options available in the application:
    1. Add student manually
    2. Generate random students (in memory)
    3. Display student results
    4. Read student data from file
    5. Generate test dataset files (1K - 10M)
    6. Run benchmarks (Compare 3 strategies)
    7. Memory address demonstration (`&student`, Rule of Three & `Human` polymorphism demo)
    8. Exit
     
    ### 3. Execute Unit Tests
    You can run the unit tests either through CTest or directly via the test binary:
     
    ```bash
    # Run via CTest
    ctest --test-dir build --output-on-failure
     
    # Or run the test executable directly for detailed per-test output
    ./build/student_tests
    ```
     
    ### 4. Generate and Open Doxygen HTML Documentation
    Generate the documentation using the provided `Doxyfile`:
     
    ```bash
    doxygen Doxyfile
    ```
     
    Once generated, open the HTML documentation in your browser:
    - **macOS**: `open html/index.html`
    - **Linux**: `xdg-open html/index.html`
    - **Windows**: `start html/index.html`
     
    ---
     
    ## Results
     
    ### Unit Test Results (V2.0)
     
    Observed output from running `./build/student_tests` and `ctest --test-dir build --output-on-failure`:
     
    | Test # | Test Case Name | Coverage | Result |
    | :---: | :--- | :--- | :---: |
    | 1 | Construction, Accessors, and Mutators | Default/parameterized constructors, getters, setters, `addHomework`, `setHomework` | **PASS** |
    | 2 | Rule of Three: Copy Constructor | Deep copy of `Human` + `Student` fields and independence after mutation | **PASS** |
    | 3 | Rule of Three: Copy Assignment, Self-Assign, Chaining | `operator=`, `this != &other` guard via pointer, `a = b = source` chaining | **PASS** |
    | 4 | Grade Calculations (Average, Median, Final, Compare) | Odd/even/empty homework vectors, weighted formula (`0.4*HW + 0.6*Exam`), `compareByName` | **PASS** |
    | 5 | Abstract Base Class `Human` & Polymorphism (V1.5) | `std::is_abstract<Human>`, `std::is_base_of<Human, Student>`, `Human*`/`Human&` `print()` dispatch | **PASS** |
    | 6 | Stream Operators (`<<`, `>>`) and `readFromStream` (V1.2) | Chained stream output/input, grade validation failure (`failbit`), fixed-count parsing | **PASS** |
    | 7 | Student Separation Strategies (Vector & List) | Strategies 1, 2, 3 (`vector`) and Strategy 3 (`list`) accuracy around boundary `5.0` | **PASS** |
     
    **Total:** `7/7` unit tests passed (`100% tests passed, 0 tests failed out of 1` in CTest).
     
    ### Optimization & Binary Size Comparison (V1.1, Apple Clang)
     
    | Optimization Level | `class` Binary Size | `struct` Binary Size |
    | :---: | :---: | :---: |
    | `-O1` | 127,840 bytes | 125,120 bytes |
    | `-O2` | 127,840 bytes | 125,120 bytes |
    | `-O3` | 127,456 bytes | 124,944 bytes |
     
    ### Container Separation Benchmark Results (Apple M2, 8 GB RAM, 5-Run Average)
     
    | Dataset Size | Container & Strategy | Avg. Separation Time (s) | Avg. Writing Time (s) | Total Time (s) |
    | ---: | :--- | ---: | ---: | ---: |
    | **1,000** | `vector` Strategy 1 (2 new containers) | 0.00006 s | 0.00091 s | **0.00097 s** |
    | | `vector` Strategy 2 (erase from original) | 0.00091 s | 0.00091 s | **0.00182 s** |
    | | `vector` Strategy 3 (`std::stable_partition`) | 0.00004 s | 0.00091 s | **0.00096 s** |
    | | `list` Strategy 1 (2 new containers) | 0.00005 s | 0.00064 s | **0.00069 s** |
    | | `list` Strategy 2 (erase from original) | 0.00003 s | 0.00064 s | **0.00066 s** |
    | | `list` Strategy 3 (`stable_partition` + `splice`) | 0.00002 s | 0.00064 s | **0.00066 s** |
    | **10,000** | `vector` Strategy 1 (2 new containers) | 0.00032 s | 0.00506 s | **0.00538 s** |
    | | `vector` Strategy 2 (erase from original) | 0.06313 s | 0.00506 s | **0.06819 s** |
    | | `vector` Strategy 3 (`std::stable_partition`) | 0.00018 s | 0.00506 s | **0.00524 s** |
    | | `list` Strategy 1 (2 new containers) | 0.00040 s | 0.00417 s | **0.00457 s** |
    | | `list` Strategy 2 (erase from original) | 0.00025 s | 0.00417 s | **0.00442 s** |
    | | `list` Strategy 3 (`stable_partition` + `splice`) | 0.00021 s | 0.00417 s | **0.00439 s** |
    | **100,000** | `vector` Strategy 1 (2 new containers) | 0.00343 s | 0.03997 s | **0.04339 s** |
    | | `vector` Strategy 2 (erase from original) | 6.34814 s | 0.03997 s | **6.38810 s** |
    | | `vector` Strategy 3 (`std::stable_partition`) | 0.00209 s | 0.03997 s | **0.04205 s** |
    | | `list` Strategy 1 (2 new containers) | 0.00376 s | 0.04188 s | **0.04564 s** |
    | | `list` Strategy 2 (erase from original) | 0.00345 s | 0.04188 s | **0.04533 s** |
    | | `list` Strategy 3 (`stable_partition` + `splice`) | 0.00252 s | 0.04188 s | **0.04440 s** |
    | **1,000,000** | `vector` Strategy 1 (2 new containers) | 0.04095 s | 0.40926 s | **0.45022 s** |
    | | `vector` Strategy 2 (erase from original) | *Skipped ($O(N^2)$)* | *Skipped* | *Prohibitive* |
    | | `vector` Strategy 3 (`std::stable_partition`) | 0.02801 s | 0.40926 s | **0.43727 s** |
    | | `list` Strategy 1 (2 new containers) | 0.05461 s | 0.41065 s | **0.46526 s** |
    | | `list` Strategy 2 (erase from original) | 0.03081 s | 0.41065 s | **0.44146 s** |
    | | `list` Strategy 3 (`stable_partition` + `splice`) | 0.02841 s | 0.41065 s | **0.43906 s** |
    | **10,000,000** | `vector` Strategy 1 (2 new containers) | 2.51957 s | 4.43848 s | **6.95805 s** |
    | | `vector` Strategy 2 (erase from original) | *Skipped ($O(N^2)$)* | *Skipped* | *Prohibitive* |
    | | `vector` Strategy 3 (`std::stable_partition`) | 1.03448 s | 4.43848 s | **5.47296 s** |
    | | `list` Strategy 1 (2 new containers) | 3.12447 s | 5.56938 s | **8.69386 s** |
    | | `list` Strategy 2 (erase from original) | 0.81249 s | 5.56938 s | **6.38187 s** |
    | | `list` Strategy 3 (`stable_partition` + `splice`) | 1.13118 s | 5.56938 s | **6.70056 s** |
     
    ---
     
    ## Screenshots
     
    > **Note:** Capture and place your screenshots in a `screenshots/` folder (or update the paths below) before creating your final V2.0 release.
     
    1. **Main Application Running (Menu, File Loading / Grade Display & Option 7 Demo)**
       <img width="348" height="159" alt="Screenshot 2026-12-09 170822" src="https://github.com/user-attachments/assets/339f193a-ecb4-4321-bdeb-839cda42310c" />
     
    2. **Unit Tests Execution (`ctest` / `student_tests` Output)**
    <img width="753" height="552" alt="image" src="https://github.com/user-attachments/assets/349825e5-15e5-4e2a-a886-6e3071ac3759" />

    3. **Doxygen HTML Documentation (`html/index.html` Class Hierarchy / Student Class)**
    <img width="2540" height="1077" alt="image" src="https://github.com/user-attachments/assets/a1594416-fb4e-4ab6-9ae1-99e3d498e9e6" />
