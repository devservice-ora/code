# 💻 Programming Assignment – Dynamic 2D Matrix Analytics Dashboard

## 🎯 Objective

This programming assignment requires you to develop a **CS-102 Introduction to C++** program that dynamically constructs and evaluates a two-dimensional matrix (`vector<vector<int>>`) of random integers. The application prompts the user for custom grid dimensions, dynamically generates the 2D vector, populates it with random data (using C++ `<random>` or `<cstdlib>`/`<ctime>`), and computes comprehensive row, column, and total matrix analytics using specialized functions. The program displays the matrix using a stylized, user-friendly grid layout and summarizes key metrics in a structured console dashboard using `<iomanip>`.

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, `#include <vector>`, `#include <iomanip>`, a proper header comment block, and `main()`.
2. **Declare Constants and Variables:** Use `constexpr` or `const` in `SCREAMING_SNAKE_CASE` for fixed values (e.g., `MIN_RANDOM_VALUE`, `MAX_RANDOM_VALUE`), and descriptive `camelCase` variables without magic numbers.
3. **Construct Dynamic 2D Vectors:** Prompt for grid dimensions, validate positive integers via `cin`/`cerr`, and safely allocate and populate a `vector<vector<int>>`.
4. **Write Modular Functions:** Design and call reusable C++ functions using `const` references (`const vector<vector<int>>&`) to compute row, column, and overall matrix analytics efficiently without unnecessary copying.
5. **Format Console Dashboards:** Use `<iomanip>` manipulators (`fixed`, `setprecision(2)`, `left`, `right`, `setw`) to render bordered grids and aligned analytical tables.
6. **Leverage AI for Code Review:** Prompt an AI coding assistant to evaluate and optimize your C++ 2D matrix code, then compile and verify both versions from the command line.

## 📌 Program Requirements

To earn full credit, your C++ solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.
2. **Required Headers:** Include `<iostream>`, `<iomanip>`, `<vector>`, and `<random>` (or `<cstdlib>` with `<ctime>`).
3. **Named Constants:** Define fixed values as named constants using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (e.g., `MIN_RANDOM_VALUE = 1`, `MAX_RANDOM_VALUE = 99`, `MIN_DIMENSION = 1`). Do **not** use hardcoded literal "magic numbers" in your validation or generation logic.
4. **Input Validation:** Prompt for `numRows` and `numCols` using `cin`. Ensure both are valid positive integers (`>= MIN_DIMENSION`). If invalid, print an error message to `cerr` and exit gracefully with `return 1;`.
5. **Dynamic 2D Vector Construction:** Use `vector<vector<int>>` sized dynamically from user input and populate it with random integers between `MIN_RANDOM_VALUE` and `MAX_RANDOM_VALUE`.
6. **Required Functions:** Define and call all required analytics functions listed in the **Required Functions** section below, using `camelCase` naming and `const vector<vector<int>>&` parameters.
7. **Formatted Output Dashboard:** Use `<iomanip>` (`fixed`, `setprecision(2)`, `left`, `right`, `setw`) to display the bordered matrix grid, row analytics, column analytics, and overall matrix summary matching the **Sample Output**.
8. **Compilation & Verification:** Compile and run both your original and AI-improved `.cpp` files from the terminal (e.g., `g++ -std=c++17 file.cpp -o app && ./app`).

## ⚖️ Course & Academic Integrity Requirements

1. **AI Acceptable Use & Code Ownership:** In accordance with the Course Policy, AI tools may be used solely as learning aids (e.g., concept exploration, logic review). Direct generation or blind copy-pasting of assignment code is strictly prohibited.
2. **Oral Defense & Code Review Prep:** You must be prepared to explain your submitted code line by line during a live code review. If you cannot explain the logic, algorithms, or data structures used, you will not receive credit.
3. **Output Metrics:** The program output must display:
   * Total number of rows, columns, and elements.
   * Metrics for each row: lowest, highest, total, and average values.
   * Metrics for each column: lowest, highest, total, and average values.
   * Grand total and overall average of all elements in the matrix.

## ⚙️ Required Functions

You must define and demonstrate the following functions in your program (using `camelCase` naming and `const` reference parameters):

* `int getTotal(const vector<vector<int>>& matrix)`  
  Accepts a 2D vector and returns the total sum of all values in the matrix.
* `double getAverage(const vector<vector<int>>& matrix)`  
  Accepts a 2D vector and returns the average of all values in the matrix.
* `int getRowTotal(const vector<vector<int>>& matrix, int rowIndex)`  
  Accepts a 2D vector and a row index, returning the total sum of values in the specified row.
* `int getColumnTotal(const vector<vector<int>>& matrix, int colIndex)`  
  Accepts a 2D vector and a column index, returning the total sum of values in the specified column.
* `int getHighestInRow(const vector<vector<int>>& matrix, int rowIndex)`  
  Accepts a 2D vector and a row index, returning the highest value in that row.
* `int getLowestInRow(const vector<vector<int>>& matrix, int rowIndex)`  
  Accepts a 2D vector and a row index, returning the lowest value in that row.

> **Note:** You are encouraged to define additional helper functions—such as `getHighestInColumn`, `getLowestInColumn`, or display helpers—to support the required column metrics and keep your code modular.

## 🧩 C++ Starter Program Template

Create a file named `Assignment-<your name>-Original.cpp`, add your header comment block (Name, Description, Course: CS-102 Introduction to C++, Due Date), and use the scaffold below:

```cpp
#include <iostream>
#include <iomanip>
#include <vector>
#include <random>

using namespace std;

// Constants (Required)
constexpr int MIN_DIMENSION = 1;
constexpr int MIN_RANDOM_VALUE = 1;
constexpr int MAX_RANDOM_VALUE = 99;

// Function prototypes
int getTotal(const vector<vector<int>>& matrix);
double getAverage(const vector<vector<int>>& matrix);
int getRowTotal(const vector<vector<int>>& matrix, int rowIndex);
int getColumnTotal(const vector<vector<int>>& matrix, int colIndex);
int getHighestInRow(const vector<vector<int>>& matrix, int rowIndex);
int getLowestInRow(const vector<vector<int>>& matrix, int rowIndex);

int main() {
    int numRows = 0;
    int numCols = 0;

    cout << "=== Dynamic 2D Matrix Analytics Dashboard ===\n\n";

    // 1. Input & Validation
    // TODO: Prompt for numRows and validate via cin/cerr (>= MIN_DIMENSION)
    // TODO: Prompt for numCols and validate via cin/cerr (>= MIN_DIMENSION)


    // 2. Dynamic 2D Vector Construction & Random Population
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(MIN_RANDOM_VALUE, MAX_RANDOM_VALUE);

    vector<vector<int>> matrix(numRows, vector<int>(numCols, 0));
    // TODO: Use nested for loops to populate matrix[r][c] = dist(gen);


    // 3. Formatted Matrix Grid Output
    // TODO: Display matrix data grid with borders and aligned columns using setw()


    // 4. Row & Column Analytics Output
    cout << fixed << setprecision(2);
    // TODO: Loop over rows and display Lowest, Highest, Total, Average
    // TODO: Loop over columns and display Lowest, Highest, Total, Average


    // 5. Overall Matrix Summary
    // TODO: Display Total Rows, Total Columns, Total Elements, Grand Total, Overall Average


    return 0;
}

// TODO: Implement all required function definitions below
int getTotal(const vector<vector<int>>& matrix) {
    return 0;
}

double getAverage(const vector<vector<int>>& matrix) {
    return 0.0;
}

int getRowTotal(const vector<vector<int>>& matrix, int rowIndex) {
    return 0;
}

int getColumnTotal(const vector<vector<int>>& matrix, int colIndex) {
    return 0;
}

int getHighestInRow(const vector<vector<int>>& matrix, int rowIndex) {
    return 0;
}

int getLowestInRow(const vector<vector<int>>& matrix, int rowIndex) {
    return 0;
}
```

## 🖥️ Sample Output

Your program output should look clean, intuitive, and meaningful, starting with prompts similar to the following run:

```text
=== Dynamic 2D Matrix Analytics Dashboard ===

Enter Number of Rows : 3
Enter Number of Columns : 4

===============================================
MATRIX DATA GRID
===============================================
+-----------+----+----+----+----+
| Row / Col | C0 | C1 | C2 | C3 |
+-----------+----+----+----+----+
| Row 0     | 42 | 17 | 88 | 53 |
+-----------+----+----+----+----+
| Row 1     | 91 | 24 | 11 | 67 |
+-----------+----+----+----+----+
| Row 2     | 35 | 76 | 49 | 12 |
+-----------+----+----+----+----+

ROW ANALYTICS
Row      Lowest   Highest   Total   Average
Row 0        17        88     200     50.00
Row 1        11        91     193     48.25
Row 2        12        76     172     43.00

COLUMN ANALYTICS
Column   Lowest   Highest   Total   Average
Col 0        35        91     168     56.00
Col 1        17        76     117     39.00
Col 2        11        88     148     49.33
Col 3        12        67     132     44.00

===============================================
OVERALL MATRIX SUMMARY
===============================================
Total Rows      : 3
Total Columns   : 4
Total Elements  : 12
Grand Total     : 565
Overall Average : 47.08
===============================================
```

## 🚀 Submission Guidelines & Step-by-Step Instructions

Follow the three-stage development process to complete and submit your programming assignment:

### 1️⃣ Step 1: Develop & Validate Your Original Solution

1. Write and complete `Assignment-<your name>-Original.cpp` independently based on the course prompts and technical requirements.
2. Compile and run your program locally from the terminal.
3. Verify that your program runs successfully and produces the correct output.
4. Take a clear screenshot of your running program's output window (with the terminal prompt visible).

### 2️⃣ Step 2: AI-Assisted Peer Review & Optimization

1. Once your original C++ program runs successfully, present your source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it to review your code for:
   * Efficiency and `const` reference usage
   * Readability and `constexpr` constant abstraction
   * Error handling and input validation safety
   * Modular function structure and `<iomanip>` formatting
3. Evaluate the suggestions provided by the AI. Save your optimized code as `Assignment-<your name>-AI-Improved.cpp`.
4. Compile and run your new, optimized code to verify it works without errors.
5. Take a clear screenshot of your optimized program's output window (with the terminal prompt visible).

### 3️⃣ Step 3: Comprehensive Technical Reflection – What Have You Learned?

1. Write an in-depth analytical reflection paragraph (**5 to 10 sentences**) explaining your program design and execution.
2. Provide a detailed breakdown of your 2D `vector` construction strategy, nested indexing/iteration logic, and how you avoided out-of-range errors.
3. Discuss how boundary condition handling, `const` references, and modular function architecture were structured to maintain data integrity.
4. Critically evaluate the feedback received from your AI peer reviewer during Step 2, explaining which specific optimizations were integrated and why they enhanced maintainability.

## ✅ Final Submission Checklist

Ensure you have gathered all required deliverables and upload all components to your assignment portal:

* [ ] `Assignment-<your name>-Original.cpp` (Your independent, fully functional source code before AI optimization)
* [ ] `Assignment-<your name>-AI-Improved.cpp` (Your refined source code after implementing AI peer-review suggestions)
* [ ] Screenshot of your Original program output (Clear visual verification with terminal prompt visible)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification with terminal prompt visible)
* [ ] Extended Technical Reflection Paragraph (A 5–10 sentence analytical reflection covering 2D vector architecture, nested loops, algorithmic flow, and AI peer-review evaluation)