# 💻 Programming Assignment – Savings Account Ledger with Parallel Vectors

## 🎯 Objective

This assignment builds directly upon the simulation logic of tracking a savings account's transactions dynamically across months in **CS-102 Introduction to C++**. Instead of discarding month-by-month values by overwriting scalar variables, you will elevate your application architecture by introducing **parallel vectors** (`std::vector`).

Each vector will represent a specific financial property (Deposits, Withdrawals, Interest Earned, and Account Balances) sharing a common index tracking the month. You will demonstrate vector manipulation by dynamically appending a new adjustment item (a loyalty bonus) to these vectors using `.push_back()` before executing the final balance calculations, running an AI peer optimization review, and generating a comprehensive financial ledger report.

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, `#include <vector>`, a proper header comment block, and `main()`.
2. **Declare Constants and Variables:** Use `constexpr` or `const` in `SCREAMING_SNAKE_CASE` for fixed values (e.g., `MAX_MONTHS`, `MONTHS_IN_YEAR`, `BONUS_DEPOSIT`), and descriptive `camelCase` variables and vectors without magic numbers.
3. **Manage Parallel Vectors:** Store and synchronize multi-property monthly records across independent `vector<double>` containers using `.push_back()` and shared indexing.
4. **Implement Input Validation:** Read user input via `cin`, detect invalid data types, negative balances, or out-of-range month counts, report errors using `cerr`, and exit gracefully with `return 1;`.
5. **Format Console Output:** Use `<iomanip>` manipulators (`fixed`, `setprecision(2)`, `left`, `right`, `setw`) to produce a neatly aligned, tabular transactional ledger and summary report.
6. **Leverage AI for Code Review:** Prompt an AI coding assistant to evaluate and optimize your C++ vector code, then compile and verify both versions from the command line.

## 📌 Program Requirements

To earn full credit, your C++ solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.
2. **Required Headers:** Include `<iostream>`, `<iomanip>`, and `<vector>`.
3. **Named Constants:** Define fixed values as named constants using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (`MAX_MONTHS = 100`, `MONTHS_IN_YEAR = 12.0`, `BONUS_DEPOSIT = 50.0`, `BONUS_WITHDRAWAL = 0.0`, `BONUS_INTEREST = 0.0`). Do **not** use hardcoded literal "magic numbers" in your validation or calculation logic.
4. **Parallel Vectors & Variables:** Declare and initialize parallel `vector<double>` containers (`monthlyDeposits`, `monthlyWithdrawals`, `monthlyInterest`, `closingBalances`) and scalar accumulators (`totalDeposits`, `totalWithdrawals`, `totalInterestEarned`, `finalSavingsBalance`) using descriptive `camelCase` names.
5. **Input Validation:**
   * Prompt for and validate `annualInterestRate`, `startingBalance`, and `numberOfMonths` using `cin`.
   * If `startingBalance < 0.0` or non-numeric input is entered, print an error message to `cerr` and exit immediately with `return 1;`.
   * Ensure `numberOfMonths` is between `1` and `MAX_MONTHS`. If invalid, print an error message to `cerr` and exit with `return 1;`.
   * Inside the simulation loop, if `currentBalance < 0.0`, print an account-closure warning to `cerr` and exit immediately with `return 1;`.
6. **Loyalty Bonus Item:** After the loop finishes, append a special bonus record across all four parallel vectors (`BONUS_DEPOSIT`, `BONUS_WITHDRAWAL`, `BONUS_INTEREST`, and the updated `currentBalance`) so all vectors remain the exact same length.
7. **Formatted Output:** Use `<iomanip>` (`fixed`, `setprecision(2)`, `left`, `right`, `setw`) to print the aligned transactional history log and final summary report matching the **Sample Program Output**.
8. **Compilation & Verification:** Compile and run both your original and AI-improved `.cpp` files from the terminal (e.g., `g++ -std=c++17 file.cpp -o app && ./app`).

## 🏗️ Architectural Concept: Representing Items via Parallel Vectors

When writing programs in C++, we often need to track complex "items" that possess multiple individual properties. While a `struct` or `class` binds these properties into a single unit, a **Parallel Vector** architecture achieves the same tracking capabilities by spreading those properties across distinct vectors that share an identical indexing scheme.

In this programming assignment, an individual **"Monthly Record Item"** is comprised of five separate properties:

1. **Month Number** (Implicitly managed via the vector index $i + 1$)
2. **Deposit Amount** (Tracked in `monthlyDeposits`)
3. **Withdrawal Amount** (Tracked in `monthlyWithdrawals`)
4. **Interest Earned** (Tracked in `monthlyInterest`)
5. **Closing Balance** (Tracked in `closingBalances`)

By ensuring that index $0$ refers exclusively to Month 1's financial data, index $1$ refers to Month 2's data, and index $i$ refers to Month $i + 1$, the vectors remain perfectly synchronized. When you want to add a brand-new item to your collection, you simply call `.push_back()` on all structural vectors simultaneously so their lengths stay identical.

## 🚀 Step-by-Step Implementation Guide

### 1️⃣ Step 1: Initialize Constants & Parallel Vectors

Declare your required `constexpr` constants and independent empty parallel vectors inside `main()`:

```cpp
constexpr int MAX_MONTHS = 100;
constexpr double MONTHS_IN_YEAR = 12.0;
constexpr double BONUS_DEPOSIT = 50.0;
constexpr double BONUS_WITHDRAWAL = 0.0;
constexpr double BONUS_INTEREST = 0.0;

vector<double> monthlyDeposits;
vector<double> monthlyWithdrawals;
vector<double> monthlyInterest;
vector<double> closingBalances;
```

### 2️⃣ Step 2: Populate the History Vectors Sequentially

Run your transaction simulation `for` loop from `i = 0` to `numberOfMonths - 1`. In each iteration, prompt for deposits and withdrawals for Month `i + 1`, update `currentBalance`, validate against insolvency, calculate monthly interest, and append each calculated field directly to your parallel vectors using `.push_back()`.

### 3️⃣ Step 3: Add a New Item to the Vectors

Once the user loop finishes, manually append a brand-new transaction record item representing a special bonus adjustment (`BONUS_DEPOSIT`, `BONUS_WITHDRAWAL`, `BONUS_INTEREST`). Update `currentBalance` with the bonus, append it to `closingBalances`, and ensure all vectors remain the same length.

### 4️⃣ Step 4: Process Vectors to Calculate Totals

Create a separate, final processing loop that iterates from `size_t i = 0` to `closingBalances.size() - 1`. Read the elements of each vector to accumulate grand totals. The element at the very end of `closingBalances` (`closingBalances.back()`) will represent the definitive **Savings Account Balance**.

## 🧩 C++ Starter Program Template

Create a file named `Assignment-<your name>-Original.cpp`, add your header comment block (Name, Description, Course: CS-102 Introduction to C++, Due Date), and use the scaffold below:

```cpp
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

int main() {
    // 1. Constants (Required)
    constexpr int MAX_MONTHS = 100;
    constexpr double MONTHS_IN_YEAR = 12.0;
    constexpr double BONUS_DEPOSIT = 50.0;
    constexpr double BONUS_WITHDRAWAL = 0.0;
    constexpr double BONUS_INTEREST = 0.0;

    // 2. Parallel Vectors tracking properties of each monthly item
    vector<double> monthlyDeposits;
    vector<double> monthlyWithdrawals;
    vector<double> monthlyInterest;
    vector<double> closingBalances;

    // Scalar variables & accumulators initialized to prevent garbage data
    double annualInterestRate = 0.0;
    double startingBalance = 0.0;
    int numberOfMonths = 0;

    double totalDeposits = 0.0;
    double totalWithdrawals = 0.0;
    double totalInterestEarned = 0.0;
    double finalSavingsBalance = 0.0;

    // 3. Input & Validation
    // TODO: Prompt for annualInterestRate and startingBalance
    // TODO: Validate inputs using cin/cerr; exit with return 1 if startingBalance < 0.0
    // TODO: Prompt for numberOfMonths and ensure it is between 1 and MAX_MONTHS


    double currentBalance = startingBalance;

    // 4. Simulation Loop to populate parallel vector elements
    for (int i = 0; i < numberOfMonths; ++i) {
        double deposit = 0.0;
        double withdrawal = 0.0;
        double interest = 0.0;

        // TODO: Prompt for Month (i + 1) deposit and push_back to monthlyDeposits
        // TODO: Prompt for Month (i + 1) withdrawal and push_back to monthlyWithdrawals
        // TODO: Apply transactions to update currentBalance
        // TODO: Check for account insolvency (< 0.0); warn via cerr and return 1 if true
        // TODO: Calculate compounding monthly interest using MONTHS_IN_YEAR and push_back to monthlyInterest
        // TODO: Add interest to currentBalance and push_back to closingBalances
    }

    // 5. Add a new item to the vectors (Special Account Loyalty Bonus Item)
    cout << "\n--- Applying Account Loyalty Bonus Item ---\n";
    // TODO: push_back BONUS_DEPOSIT, BONUS_WITHDRAWAL, and BONUS_INTEREST
    // TODO: Add BONUS_DEPOSIT to currentBalance and push_back to closingBalances


    // 6. Calculate Final Balances by processing vector elements
    // TODO: Loop over all recorded items (size_t i = 0; i < closingBalances.size(); ++i)
    //       Accumulate into totalDeposits, totalWithdrawals, and totalInterestEarned.
    // TODO: Retrieve finalSavingsBalance from closingBalances.back()


    // 7. Output formatted history ledger and final summary report
    cout << fixed << setprecision(2);
    cout << "\n=======================================================\n";
    cout << "TRANSACTION HISTORY LOG\n";
    cout << "=======================================================\n";
    cout << left << setw(7) << "Month"
         << setw(13) << "Deposit"
         << setw(13) << "Withdrawal"
         << setw(13) << "Interest"
         << "Balance\n";

    // TODO: Loop over all recorded items and display columns aligned with setw()


    cout << "-------------------------------------------------------\n";
    // TODO: Print final financial summaries formatted to two decimal places


    return 0;
}
```

### 5️⃣ Step 5: AI-Assisted Peer Review & Optimization

1. Once your original parallel vector code compiles and runs successfully, present your full source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it explicitly:
   > *"Review my C++ parallel vector code for optimization, input validation safety, readability, `constexpr` constant usage, and `<iomanip>` table alignment."*
3. Evaluate the suggestions provided by the AI. Create a new file named `Assignment-<your name>-AI-Improved.cpp` and implement refinements that improve your program while preserving the core parallel-vector requirements and calculations.
4. Compile and run your new, optimized code to verify it executes without errors.
5. Take a clear screenshot of your optimized program's output window (with the terminal prompt visible).

### 6️⃣ Step 6: Program Explanation & Reflection – What Have You Learned?

Write a brief paragraph (**3–5 sentences**) explaining your updated program. Describe:
* What new C++ concepts you learned or reinforced *(e.g., `vector<double>`, `.push_back()`, `.size()`, `.back()`, `constexpr` constants, `cin`/`cerr` validation, `<iomanip>` alignment)*
* The logic behind processing synchronous data fields via parallel vectors
* How you integrated or evaluated the safety and style feedback provided by your AI peer reviewer

## 🖥️ Sample Program Output

```text
Enter the annual interest rate as a decimal (e.g., 0.05 for 5%): 0.05
Enter the starting balance of your account: $10000.00
Enter the number of months that your bank account has been open: 2
Enter the amount deposited during month 1: $500.00
Enter the amount withdrawn during month 1: $200.00
Enter the amount deposited during month 2: $100.00
Enter the amount withdrawn during month 2: $50.00

--- Applying Account Loyalty Bonus Item ---

=======================================================
TRANSACTION HISTORY LOG
=======================================================
Month  Deposit      Withdrawal   Interest     Balance
1      $   500.00   $   200.00   $    42.92   $ 10342.92
2      $   100.00   $    50.00   $    43.30   $ 10436.22
3      $    50.00   $     0.00   $     0.00   $ 10486.22
-------------------------------------------------------
The final savings account balance is:   $   10486.22
The total amount you have deposited is: $     650.00
The total amount you have withdrawn is: $     250.00
The total amount of interest earned is: $      86.22
```

## ✅ Final Submission Checklist

Before submitting, upload all required items to your assignment portal:

* [ ] `Assignment-<your name>-Original.cpp` (Your independent, functional parallel vector implementation prior to AI code refinement)
* [ ] `Assignment-<your name>-AI-Improved.cpp` (Your refined source code after implementing the AI peer-review optimizations)
* [ ] Screenshot of your Original program output (Clear visual confirmation with terminal prompt visible)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification with terminal prompt visible)
* [ ] Program Explanation & Reflection Paragraph (Your 3–5 sentence summary of what you learned as indicated in Step 6, submitted either as a separate document or inline text as directed by the portal)

> **Note:** Missing any of the deliverables above will result in an incomplete submission or a deduction in grading points.