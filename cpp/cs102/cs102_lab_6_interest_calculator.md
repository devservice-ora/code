# 💻 Programming Assignment – Interest Calculator

## 🎯 Objective

This programming assignment challenges you to develop a **CS-102 Introduction to C++** Interest Calculator that processes loan data, handles structured data storage with parallel vectors, and outputs formatted results. You will write a program that prompts the user for a loan amount and an interest rate, calculates the corresponding interest using a dedicated function, and dynamically stores these records. The final structured data must be formatted neatly using `<iomanip>` and written to both the console and an external output file (`<fstream>`).

To complete this assignment, you will follow a three-stage software development workflow:

* Develop a fully functional, independent original solution.
* Review & optimize your code by using an AI assistant as a technical peer reviewer.
* Reflect on your implementation choices and the AI's suggestions in a brief written explanation.

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, `#include <vector>`, `#include <fstream>`, a proper header comment block, and `main()`.
2. **Declare Constants and Variables:** Use `constexpr` or `const` in `SCREAMING_SNAKE_CASE` for fixed values (e.g., `PERCENT_DIVISOR`, `OUTPUT_FILENAME`), and descriptive `camelCase` variables without magic numbers.
3. **Write Modular Functions:** Design and call a reusable function to compute loan interest from the loan amount and interest rate.
4. **Manage Parallel Vectors:** Store loan calculation history dynamically across synchronized `vector<double>` containers (`amounts`, `rates`, `interests`) using `.push_back()`.
5. **Implement File & Console I/O:** Use `<iomanip>` manipulators (`fixed`, `setprecision`, `left`, `right`, `setw`) to format aligned columns and write the final report to both `cout` and an external text file via `ofstream`.
6. **Leverage AI for Code Review:** Prompt an AI coding assistant to evaluate and optimize your C++ code, then compile and verify both versions from the command line.

## 📌 Program Requirements

To earn full credit, your C++ solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.
2. **Required Headers:** Include `<iostream>`, `<iomanip>`, `<vector>`, `<fstream>`, and `<string>`.
3. **Named Constants:** Define fixed values as named constants using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (e.g., `PERCENT_DIVISOR = 100.0`, `OUTPUT_FILENAME = "interest_report.txt"`). Do **not** use hardcoded literal "magic numbers" in your calculation or formatting logic.
4. **Interest Calculation Function:** Create a dedicated function `double calculateInterest(double loanAmount, double interestRate)` using the formula:
   $$
   \text{loanAmount} \times \left(\frac{\text{interestRate}}{\text{PERCENT\_DIVISOR}}\right)
   $$
5. **Parallel Vectors & Variables:** Declare and initialize parallel `vector<double>` containers (`amounts`, `rates`, `interests`) and local variables using descriptive `camelCase` names.
6. **Input Validation:** Prompt for `loanAmount` and `interestRate` using `cin`. Check for invalid or non-numeric input using `cerr` and exit gracefully with `return 1;` if invalid.
7. **Formatted Console & File Output:**
   * Display `loanAmount` and `interest` rounded to **2 decimal places** and `interestRate` rounded to **3 decimal places** using `fixed` and `setprecision()`.
   * Align columns neatly using `setw()` and write the exact same formatted table to both the console (`cout`) and the external output file (`ofstream`).
8. **Compilation & Verification:** Compile and run both your original and AI-improved `.cpp` files from the terminal (e.g., `g++ -std=c++17 file.cpp -o app && ./app`).

## 🖥️ Console Interaction Example

```text
*** Interest Calculator ***

Enter loan amount: 520000
Enter interest rate: 5.375
Interest amount: 27950.00

Continue? (y/n): y

Enter loan amount: 4944.5
Enter interest rate: 1.3
Interest amount: 64.28

Continue? (y/n): n

AMOUNT       RATE     INTEREST
520000.00   5.375     27950.00
4944.50     1.300        64.28
```

## 🧩 C++ Starter Program Template

Create a file named `Lab-<your name>-Original.cpp`, add your header comment block (Name, Description, Course: CS-102 Introduction to C++, Due Date), and use the scaffold below:

```cpp
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

// Constants (Required)
constexpr double PERCENT_DIVISOR = 100.0;
const string OUTPUT_FILENAME = "interest_report.txt";

// Function prototype
double calculateInterest(double loanAmount, double interestRate);

int main() {
    // 1. Parallel Vectors to store calculation history
    vector<double> amounts;
    vector<double> rates;
    vector<double> interests;

    char choice = 'y';

    cout << "*** Interest Calculator ***\n\n";

    // 2. Input & Calculation Loop
    while (choice == 'y' || choice == 'Y') {
        double loanAmount = 0.0;
        double interestRate = 0.0;

        // TODO: Prompt for loanAmount and validate numeric input via cin/cerr


        // TODO: Prompt for interestRate and validate numeric input via cin/cerr


        // TODO: Call calculateInterest() and display the immediate result (2 decimal places)


        // TODO: Store loanAmount, interestRate, and interest using .push_back()


        cout << "\nContinue? (y/n): ";
        cin >> choice;
        cout << "\n";
    }

    // 3. Formatted Console Output
    // TODO: Print table header ("AMOUNT", "RATE", "INTEREST")
    // TODO: Loop over parallel vectors and print rows with setw()
    //       (Amounts & Interest: 2 decimal places; Rate: 3 decimal places)


    // 4. External File Output
    ofstream outFile(OUTPUT_FILENAME);
    if (!outFile) {
        cerr << "Error: Could not open output file " << OUTPUT_FILENAME << ".\n";
        return 1;
    }

    // TODO: Write the same formatted table header and rows to outFile


    outFile.close();
    return 0;
}

// Function definition
double calculateInterest(double loanAmount, double interestRate) {
    // TODO: Return loanAmount * (interestRate / PERCENT_DIVISOR)
    return 0.0;
}
```

## 🚀 Step-by-Step Instructions

### 1️⃣ Step 1: Develop & Validate Your Original Solution

Independently write your C++ program (`Lab-<your name>-Original.cpp`) using the starter template and specifications above. Compile and run your code locally from the terminal to ensure it is completely functional and generates both the console table and `interest_report.txt` before moving on to the AI peer review. Take a clear, legible screenshot of your running original program's console window (with the terminal prompt visible).

### 2️⃣ Step 2: AI-Assisted Peer Review & Optimization

Present your C++ source code to an AI assistant and treat it as a technical peer reviewer. Prompt it to evaluate your code's:

* Runtime efficiency
* Readability and `constexpr` constant usage
* Vector usage and input validation safety
* Modular function and file I/O structure

Evaluate and selectively implement the suggestions. Compile and test your optimized code, saving it as `Lab-<your name>-AI-Improved.cpp`. Capture a screenshot of this program's output window (with the terminal prompt visible).

### 3️⃣ Step 3: Program Explanation & Reflection – What Have You Learned?

Write a structured, brief paragraph of **3 to 5 sentences** that covers:

* The overall purpose of your Interest Calculator
* What new C++ concepts you learned or reinforced *(e.g., functions, parallel `vector`s, `<fstream>` file output, `<iomanip>` formatting)*
* Reflections on the specific optimization suggestions you chose to accept or decline from your AI peer reviewer and why

## ✅ Final Sanity Check & Submission Checklist

> **STOP:** Before uploading your files, ensure:
>
> * Both `.cpp` files compile and run without errors. Broken code will receive zero functionality points.
> * Your screenshots are sharp, fully readable, and show the terminal prompt.
> * Your name replaces `<your name>` in your C++ filenames exactly.

Ensure you submit the following **5 distinct deliverables**:

* [ ] `Lab-<your name>-Original.cpp` (Your original fully working independent code)
* [ ] `Lab-<your name>-AI-Improved.cpp` (Your optimized code post AI peer-review)
* [ ] Screenshot of your original code's execution output
* [ ] Screenshot of your optimized code's execution output
* [ ] Your 3–5 sentence reflection paragraph (submitted inline or as directed)