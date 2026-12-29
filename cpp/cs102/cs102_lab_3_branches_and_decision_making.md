# 💻 Programming Assignment – Branches and Decision-Making

## 🎯 Objective

In this assignment, you will create a **CS-102 Introduction to C++** application to calculate monthly fees for commercial checking accounts based on a bank's pricing model.

This project will help you practice using conditional logic (`if`/`else if`/`else` statements), named constants, arithmetic calculations, input validation, and formatted console output. You will need to calculate tiered check fees, determine whether any low-balance fees apply, and correctly handle user input errors (such as negative check counts or overdrawn accounts).

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, a proper header comment block, and `main()`.
2. **Declare Constants and Variables:** Use `constexpr` or `const` in `SCREAMING_SNAKE_CASE` for fixed fee rates and thresholds, and descriptive `camelCase` variables (`double` and `int`) without magic numbers.
3. **Implement Input Validation:** Read user input via `cin`, detect invalid data types or negative values, report errors using `cerr`, and exit gracefully with `return 1;`.
4. **Use Conditional Logic:** Implement `if`/`else if`/`else` branching to apply tiered check fees, low-balance fees, and overdraft warnings accurately.
5. **Format Console Output:** Use `<iomanip>` manipulators (`fixed` and `setprecision(2)`) to display monetary values neatly rounded to two decimal places.
6. **Leverage AI for Code Review:** Prompt an AI coding assistant to evaluate and optimize your C++ code, then compile and verify both versions from the command line.

## 📌 Program Requirements

To earn full credit, your C++ solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.
2. **Named Constants:** Define all fixed values as named constants using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (e.g., `MONTHLY_BASE_FEE`, `LOW_BALANCE_THRESHOLD`, `LOW_BALANCE_FEE`, and the tiered check fee rates/thresholds). Do **not** use hardcoded literal "magic numbers" in your validation or calculation logic.
3. **Variable Initialization:** Declare and initialize variables using descriptive `camelCase` names (`double beginningBalance = 0.0;`, `int checksWritten = 0;`, `double totalFees = 0.0;`, etc.).
4. **Input Validation:**
   * Prompt for and validate `beginningBalance` using `cin`. If non-numeric input is entered, print an error message to `cerr` and exit with `return 1;`.
   * If `beginningBalance < 0.0`, display an **urgent message** indicating the account is overdrawn.
   * Prompt for and validate `checksWritten` using `cin`. Do not accept non-numeric or negative values (`< 0`). If invalid, print an error message to `cerr` and exit with `return 1;`.
5. **Formatted Output:** Include `<iomanip>` and use `fixed` and `setprecision(2)` to display all dollar amounts rounded to two decimal places.
6. **Compilation & Verification:** Compile and run both your original and AI-improved `.cpp` files from the terminal (e.g., `g++ -std=c++17 file.cpp -o app && ./app`).

## 📋 Problem Description & Logic Requirements

A bank charges $\$10.00$ per month plus the following tiered check fees for a commercial checking account:

* $\$2.50$ each for fewer than 20 checks
* $\$1.50$ each for 20–39 checks
* $\$1.00$ each for 40–59 checks
* $\$0.50$ each for 60 or more checks

### ⚙️ Additional Fees & Input Validation Constraints

1. **Low Balance Fee:** The bank charges an extra $\$15.00$ if the account balance falls below $\$400.00$ *(evaluated before any check fees are applied)*.
2. **Input Validation A:** Do not accept a negative value for the number of checks written.
3. **Input Validation B:** If a negative value is given for the beginning balance, display an urgent message indicating the account is overdrawn.

Your program must prompt the user for the beginning balance and the number of checks written, compute the final fees, and display the total monthly service charges.

## 🚀 Step-by-Step Instructions

To receive full credit for this programming assignment, you must strictly follow this three-stage development process before uploading your files:

### 1️⃣ Step 1: Develop & Validate Your Original Solution

1. Create a new file named `Assignment-<your name>-Original.cpp`.
2. Add the header comment block at the top of your file (Name, Description, Course: CS-102 Introduction to C++, Due Date).
3. Use the starter template below to write your solution independently:

```cpp
#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // 1. Constants (Required)
    // TODO: Define all required named constants using constexpr or const.
    //       (e.g., MONTHLY_BASE_FEE, LOW_BALANCE_THRESHOLD, LOW_BALANCE_FEE,
    //        check tier thresholds, and per-check fee rates).
    //       Do NOT use "magic numbers" in your logic below.


    // 2. Variables
    // TODO: Declare and initialize descriptive camelCase variables
    double beginningBalance = 0.0;
    int checksWritten = 0;
    double checkFee = 0.0;
    double lowBalanceFee = 0.0;
    double totalFees = 0.0;

    // 3. Input & Validation
    // TODO: Prompt for beginningBalance, validate numeric input with cin/cerr,
    //       and display an urgent overdraft message if negative.


    // TODO: Prompt for checksWritten, validate numeric & non-negative input
    //       using cin/cerr and return 1 on invalid input.


    // 4. Processing / Conditional Logic
    // TODO: Apply LOW_BALANCE_FEE if beginningBalance < LOW_BALANCE_THRESHOLD.


    // TODO: Calculate checkFee using if / else if / else tiers.


    // TODO: Calculate totalFees.


    // 5. Formatted Output
    cout << fixed << setprecision(2);
    cout << "\n--- Monthly Bank Fees Summary ---\n";
    // TODO: Display base fee, check fee, low balance fee, and total fees.


    return 0;
}
```

4. Compile and run your code locally using your terminal or IDE. Verify that it handles normal cases, low-balance cases, overdraft warnings, and invalid check counts correctly.
5. Take a clear screenshot of your original program's output window (with the terminal prompt visible).

### 2️⃣ Step 2: AI-Assisted Peer Review & Optimization

1. Once your original code runs successfully, present your source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it to review your code for:
   * Efficiency
   * Readability
   * Error handling
   * Idiomatic C++ structure *(e.g., `using namespace std;`, `constexpr` named constants, `camelCase` naming, clean `if`/`else if`/`else` logic, and `<iomanip>` formatting)*
3. Evaluate the suggestions provided by the AI. Create a new file named `Assignment-<your name>-AI-Improved.cpp` and implement the optimizations that improve your program while maintaining all required functionality.
4. Compile and run your new, optimized code to verify it works flawlessly.
5. Take a clear screenshot of your optimized program's output window (with the terminal prompt visible).

### 3️⃣ Step 3: Program Explanation & Reflection – What Have You Learned?

Write a brief paragraph (**3–5 sentences**) answering:
* What new C++ concepts did you learn or reinforce? *(e.g., `if`/`else if`/`else` branching, named constants, input validation with `cin`/`cerr`, `<iomanip>` formatting)*
* How did you evaluate and integrate the feedback from your AI peer reviewer?

## 🔍 Final Review Before Submission

Before uploading your files to the assignment portal, perform one final sanity check:

* **Does it compile and run?** Ensure both `.cpp` files compile and execute without errors. Code that crashes or fails to compile will not receive full credit.
* **Are the screenshots clear?** Make sure your terminal output screenshots are legible and clearly display the terminal prompt and successful execution of your programs.
* **Are the files named correctly?** Double-check that your name replaces `<your name>` in the filenames exactly as specified below.

## ✅ Final Submission Checklist

Before submitting, ensure you have gathered all required deliverables. Upload all components to your class assignment portal:

* [ ] `Assignment-<your name>-Original.cpp` (Your independent, fully functional source code before AI optimization)
* [ ] `Assignment-<your name>-AI-Improved.cpp` (Your refined source code after implementing the AI peer-review suggestions)
* [ ] Screenshot of your Original program output (Clear visual verification with terminal prompt visible)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification with terminal prompt visible)
* [ ] Program Explanation & Reflection Paragraph (Your summary of what you learned as indicated in Step 3, submitted either as a separate document or inline text as directed by the portal)

> **Note:** Missing any of the deliverables above will result in an incomplete submission or a deduction in grading points.