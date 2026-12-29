# 💻 Programming Assignment – Savings Account Balance

## 🎯 Objective

In this assignment, you will create a **CS-102 Introduction to C++** application that calculates the final balance of a savings account over a user-specified period of time measured in months. It uses an iterative simulation model (`for` loop) to track cumulative deposits, withdrawals, and monthly compounding interest, while continuously monitoring account integrity to detect and prevent negative balances.

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, a proper header comment block, and `main()`.
2. **Declare Constants and Variables:** Use `constexpr` or `const` in `SCREAMING_SNAKE_CASE` for fixed values (e.g., `MONTHS_IN_YEAR`), and descriptive `camelCase` variables (`double` and `int`) initialized to `0.0`/`0` without magic numbers or garbage data.
3. **Implement Input Validation:** Read user input via `cin`, detect invalid data types or negative starting balances, report errors using `cerr`, and exit gracefully with `return 1;`.
4. **Use Iterative Loops & Accumulators:** Implement a `for` loop to process monthly transactions, maintain running totals (accumulators), and terminate early if the account becomes overdrawn.
5. **Format Console Output:** Use `<iomanip>` manipulators (`fixed`, `setprecision(2)`, `left`, `right`, `setw`) to produce a neatly aligned, tabular financial summary report.
6. **Leverage AI for Code Review:** Prompt an AI coding assistant to evaluate and optimize your C++ code, then compile and verify both versions from the command line.

## 📌 Program Requirements

To earn full credit, your C++ solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.
2. **Named Constants:** Define fixed values as named constants using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (e.g., `MONTHS_IN_YEAR = 12.0`). Do **not** use hardcoded literal "magic numbers" in your validation or calculation logic.
3. **Variable Initialization:** Declare and explicitly initialize all variables and accumulators using descriptive `camelCase` names (`double startingBalance = 0.0;`, `double totalDeposits = 0.0;`, `double totalWithdrawals = 0.0;`, `double totalInterestEarned = 0.0;`, `int numberOfMonths = 0;`, etc.) to prevent garbage data.
4. **Input Validation:**
   * Prompt for and validate `annualInterestRate`, `startingBalance`, and `numberOfMonths` using `cin`.
   * If `startingBalance < 0.0` or non-numeric input is entered, print an error message to `cerr` and exit immediately with `return 1;`.
   * Inside the loop, if `updatedBalance < 0.0`, print an account-closure warning to `cerr` and exit the program immediately with `return 1;` (or `break;` as appropriate).
5. **Monthly Iteration & Interest Calculation:** Use a `for` loop running from `month = 1` to `numberOfMonths` to apply monthly deposits and withdrawals, then compute compounding interest:
   $$
   \text{Monthly Interest} = \left(\frac{\text{Annual Interest Rate}}{\text{MONTHS\_IN\_YEAR}}\right) \times \text{Current Balance}
   $$
6. **Formatted Output:** Include `<iomanip>` and use `fixed`, `setprecision(2)`, `setw`, `left`, and `right` to display all dollar amounts rounded to two decimal places matching the **Sample Program Output**.
7. **Compilation & Verification:** Compile and run both your original and AI-improved `.cpp` files from the terminal (e.g., `g++ -std=c++17 file.cpp -o app && ./app`).

## 🚀 Step-by-Step Implementation Guide

### 1️⃣ Step 1: Initialize Accumulators & Prevent Garbage Data

Before the loop begins, ensure all total tracking variables (`totalDeposits`, `totalWithdrawals`, `totalInterestEarned`) are explicitly initialized to `0.0`. Also, set your `updatedBalance` equal to the `startingBalance` provided by the user.

```cpp
double totalDeposits = 0.0;
double updatedBalance = startingBalance;
```

### 2️⃣ Step 2: Streamline the Loop Structure

Instead of checking `if (month == 1)` inside the loop body, seed `updatedBalance` before entering the loop. This eliminates duplicated math blocks and allows a single, clean sequence of operations for every iteration from `month = 1` to `numberOfMonths`.

### 3️⃣ Step 3: Implement Monthly Transaction Logic

Within each iteration of the `for` loop, prompt the user for the specific month's deposit and withdrawal. Add the deposit and subtract the withdrawal from the running `updatedBalance`, then accumulate these values into your tracking variables.

* **Example Walkthrough:** If the current balance is $\$1000.00$, deposit is $\$200.00$, and withdrawal is $\$50.00$:
  $$
  \text{updatedBalance} = 1000.00 + 200.00 - 50.00 = \$1150.00
  $$

### 4️⃣ Step 4: Enforce Immediate Account Validation

Immediately after applying transactions, check if `updatedBalance` has dropped below $\$0.00$. If it has, print the negative balance/account-closure warning to `cerr` and exit immediately.

```cpp
if (updatedBalance < 0.0) {
    cerr << "Account closed due to negative balance.\n";
    return 1;
}
```

### 5️⃣ Step 5: Apply Compounding Monthly Interest

If the balance remains non-negative, compute the interest earned for that month using the monthly breakdown formula. Add this result to `totalInterestEarned` and update the running `updatedBalance`.

* **Example Walkthrough:** If the annual rate is $12\%$ ($0.12$) and the balance is $\$1150.00$:
  $$
  \text{Monthly Interest} = \left(\frac{0.12}{12}\right) \times 1150.00 = \$11.50
  $$

### 6️⃣ Step 6: Format and Align Output Reports

Once the loop terminates successfully, use `<iomanip>` manipulators (`fixed`, `setprecision(2)`, `left`, `right`, `setw`) to output a polished, tabular summary financial report.

```cpp
cout << fixed << setprecision(2);
cout << left << setw(40) << "Ending Balance:" << "$" << right << setw(10) << updatedBalance << "\n";
```

## 🧩 C++ Starter Program Template

Create a file named `Assignment-<your name>-Original.cpp`, add your header comment block (Name, Description, Course: CS-102 Introduction to C++, Due Date), and use the scaffold below:

```cpp
#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // 1. Constants (Required)
    // TODO: Define all required named constants using constexpr or const.
    //       (e.g., MONTHS_IN_YEAR = 12.0).
    //       Do NOT use "magic numbers" in your logic below.


    // 2. Variables & Accumulators (Initialized to prevent garbage data)
    double startingBalance = 0.0;
    double annualInterestRate = 0.0;
    double depositPerMonth = 0.0;
    double withdrawalPerMonth = 0.0;
    double monthlyInterest = 0.0;

    double updatedBalance = 0.0;
    double totalDeposits = 0.0;
    double totalWithdrawals = 0.0;
    double totalInterestEarned = 0.0;
    int numberOfMonths = 0;

    // 3. Input & Validation
    // TODO: Prompt for annualInterestRate, startingBalance, and numberOfMonths
    // TODO: Validate inputs using cin/cerr; exit with return 1 if startingBalance < 0.0


    // Seed updatedBalance before entering the loop
    updatedBalance = startingBalance;

    // 4. Simulation Loop
    for (int month = 1; month <= numberOfMonths; ++month) {
        // TODO: 1. Prompt for current month deposit and withdrawal
        // TODO: 2. Update updatedBalance & add to totalDeposits / totalWithdrawals
        // TODO: 3. Check for negative balance (< 0.0); warn via cerr & terminate if true
        // TODO: 4. Calculate monthlyInterest using MONTHS_IN_YEAR & update balances
    }

    // 5. Formatted Output
    cout << fixed << setprecision(2);
    cout << "\n";
    // TODO: Output final financial summary aligned using left, right, and setw()


    return 0;
}
```

## 🖥️ Sample Program Output

When executed correctly, your program's terminal interaction and final summary alignment must match the format below:

```text
Enter the annual interest rate as a decimal (e.g., 0.05 for 5%): 0.05
Enter the starting balance of your account: $10000.00
Enter the number of months that your bank account has been open: 3
Enter the amount deposited during month 1: $500.00
Enter the amount withdrawn during month 1: $200.00
Enter the amount deposited during month 2: $0.00
Enter the amount withdrawn during month 2: $150.00
Enter the amount deposited during month 3: $1200.00
Enter the amount withdrawn during month 3: $300.00

The ending balance of your account is:  $ 11116.53
The total amount you have deposited is: $  1700.00
The total amount you have withdrawn is: $   650.00
The total amount of interest earned is: $   116.53
```

## 🤖 Review, Optimization & Reflection

### 1️⃣ AI-Assisted Peer Review & Optimization

1. Once your original code compiles and runs successfully, present your source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it to review your code for:
   * Efficiency
   * Readability
   * Error handling / input validation
   * Idiomatic C++ structure *(e.g., `using namespace std;`, `constexpr` named constants, `camelCase` naming, clean `for` loop structure, and `<iomanip>` alignment)*
3. Evaluate the suggestions provided by the AI. Create a new file named `Assignment-<your name>-AI-Improved.cpp` and implement the optimizations that improve your program while maintaining the required core functionality.
4. Compile and run your new, optimized code to verify it works flawlessly.
5. Take a clear screenshot of your optimized program's output window (with the terminal prompt visible).

### 2️⃣ Program Explanation & Reflection – What Have You Learned?

Write a brief paragraph (**3–5 sentences**) answering:

* What new C++ concepts did you learn or reinforce? *(e.g., `for` loops, accumulators, early termination on negative balance, `cin`/`cerr` validation, `<iomanip>` alignment with `setw`)*
* How did you evaluate and integrate the feedback from your AI peer reviewer?

## ✅ Final Submission Checklist

Before submitting, ensure you have gathered all required deliverables. Upload all components to your class assignment portal:

* [ ] `Assignment-<your name>-Original.cpp` (Your independent, fully functional source code before AI optimization)
* [ ] `Assignment-<your name>-AI-Improved.cpp` (Your refined source code after implementing the AI peer-review suggestions)
* [ ] Screenshot of your Original program output (Clear visual verification with terminal prompt visible)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification with terminal prompt visible)
* [ ] Program Explanation & Reflection Paragraph (Your 3–5 sentence summary of what you learned, submitted either as a separate document or inline text as directed by the portal)

> **Note:** Missing any of the deliverables above will result in an incomplete submission or a deduction in grading points.