# 💻 Programming Assignment – Savings Account Ledger with Parallel Lists

## 📝 Assignment Description

This assignment builds directly upon the simulation logic of tracking a savings account's transactions dynamically across months. Instead of discarding month-by-month values by overwriting scalar variables, you will elevate your application architecture by introducing **parallel lists**.

Each list will represent a specific financial property (Deposits, Withdrawals, Interest Earned, and Account Balances) sharing a common index tracking the month. You will demonstrate list manipulation by dynamically appending a new adjustment item (a loyalty bonus) to these lists before executing the final balance calculations, running an AI peer optimization review, and generating a comprehensive financial ledger report.

## 🏗️ Architectural Concept: Representing Items via Parallel Lists

When writing programs in Python, we often need to track complex "items" that possess multiple individual properties. While a dictionary, dataclass, or class binds these properties into a single unit, a **Parallel List** architecture achieves the same tracking capabilities by spreading those properties across distinct lists that share an identical indexing scheme.

In this programming assignment, an individual **"Monthly Record Item"** is comprised of five separate properties:

1. **Month Number** (Implicitly managed via the list index $i + 1$)
2. **Deposit Amount** (Tracked in `monthly_deposits`)
3. **Withdrawal Amount** (Tracked in `monthly_withdrawals`)
4. **Interest Earned** (Tracked in `monthly_interest`)
5. **Closing Balance** (Tracked in `closing_balances`)

By ensuring that index $0$ refers exclusively to Month 1's financial data, index $1$ refers to Month 2's data, and index $i$ refers to Month $i + 1$, the lists remain perfectly synchronized. When you want to add a brand-new item to your collection, you simply call `.append()` on all structural lists simultaneously so their lengths stay identical.

## 🎯 Core Objectives & Logic Flow

* **Parallel List Initialization:** Instantiating synchronized empty lists to keep a permanent historical ledger of the account's progression.
* **List Expansion (Adding a New Item):** After processing the user-specified monthly timeline, append a unique, additional transaction record (an account loyalty bonus) to the end of each list.
* **List-Based Financial Calculation:** Iterate through your populated lists to accumulate total deposits, total withdrawals, cumulative interest, and evaluate the final "Savings Account Balance" through sequential data processing.
* **AI Peer Optimization Review:** Presenting your completed source code to an AI system to analyze list structure, input validation, Pythonic idioms, and logic flow.
* **Tabular String Formatting:** Use Python f-strings (with width and precision specifiers) to loop over the list history and output a detailed transactional ledger, followed by a summary report aligned cleanly to two decimal places.

## 🚀 Step-by-Step Implementation Guide

### 1️⃣ Step 1: Initialize Parallel Lists

Declare independent empty parallel lists inside your `main()` function to hold the properties for each month:

```python
MAX_MONTHS = 100
monthly_deposits = []
monthly_withdrawals = []
monthly_interest = []
closing_balances = []
```

### 2️⃣ Step 2: Populate the History Lists Sequentially

Run your transaction simulation loop from month 1 up to the total number of months. In each iteration $i$, prompt for deposits and withdrawals, calculate the monthly interest, and update the current balance. Append these calculated fields directly to your parallel lists.

### 3️⃣ Step 3: Add a New Item to the Lists

Once the user loop finishes, manually append a brand-new transaction record item representing a special bonus adjustment (a $\$50.00$ deposit, $\$0.00$ withdrawal, and $\$0.00$ interest). Update `current_balance` with the bonus, append it to `closing_balances`, and ensure all lists remain the same length.

### 4️⃣ Step 4: Process Lists to Calculate Totals

Create a separate, final processing loop that iterates over your completed lists (using `range(len(closing_balances))` or `zip()`). Read the elements of each list to accumulate grand totals. The element at the very end of `closing_balances` (`closing_balances[-1]`) will represent the definitive **Savings Account Balance**.

## 🧩 Python Starter Program Template

Use the following scaffold structure to build out your implementation. Replace the `TODO` comments with your active logic and math statements:

```python
import sys


def main():
    MAX_MONTHS = 100

    # Parallel lists tracking properties of each monthly item
    monthly_deposits = []
    monthly_withdrawals = []
    monthly_interest = []
    closing_balances = []

    # Accumulators for the final calculation stage
    total_deposits = 0.0
    total_withdrawals = 0.0
    total_interest_earned = 0.0
    final_savings_balance = 0.0

    # TODO: Prompt for annual_interest_rate (float) and starting_balance (float)
    # TODO: Perform input validation on starting_balance (terminate with sys.exit() if < 0)
    # TODO: Prompt for number_of_months (int) the account has been open
    # TODO: Perform a safety boundary check ensuring number_of_months is between 1 and MAX_MONTHS

    current_balance = starting_balance

    # Simulation Loop to populate parallel list elements
    for i in range(number_of_months):
        # TODO: Prompt user for current month's deposit (Month i + 1) and append to monthly_deposits
        # TODO: Prompt user for current month's withdrawal (Month i + 1) and append to monthly_withdrawals
        # TODO: Apply transactions to update the running current_balance
        # TODO: Check for account insolvency (< 0), output error message and terminate if true
        # TODO: Calculate compounding monthly interest and append to monthly_interest
        # TODO: Add calculated interest to the running current_balance
        # TODO: Append the definitive final balance property for this month into closing_balances
        pass

    # Add a new item to the lists (Special Account Loyalty Bonus Item)
    print("\n--- Applying Account Loyalty Bonus Item ---")
    # TODO: Append a new item across all parallel lists with properties:
    #       Deposit = 50.00, Withdrawal = 0.00, Interest = 0.00
    # TODO: Add the new item's deposit directly to the running current_balance
    # TODO: Append current_balance to the closing_balances list

    # Calculate Final Balances by processing list elements
    # TODO: Create a separate for loop that iterates over all recorded items.
    #       Inside, accumulate values into total_deposits, total_withdrawals, and total_interest_earned.
    # TODO: Retrieve final_savings_balance from the very last element of closing_balances

    # Output formatted history ledger and final summary report using f-strings
    # TODO: Print a formatted transactional table header.
    # TODO: Create a loop to display every recorded item dynamically out of your parallel lists.
    #       Ensure values are cleanly arranged into columns matching the sample output.
    # TODO: Print the final financial summaries (Savings Account Balance, Totals)
    #       formatted strictly to two decimal places.


if __name__ == "__main__":
    main()
```

### 5️⃣ Step 5: AI-Assisted Peer Review & Optimization

1. Once your original parallel list code runs successfully, present your full source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it explicitly:
   > *"Review my Python parallel list code for optimization, input validation safety, readability, Pythonic idioms, and logic flow efficiency."*
3. Evaluate the suggestions provided by the AI. Implement refinements that improve your program (such as `try`/`except` input validation, `zip()` / `enumerate()` iteration, or helper functions) while preserving the core parallel-list requirements and calculations.
4. Run your new, optimized code to verify it executes without errors.
5. Take a clear screenshot of your optimized program's output window.

### 6️⃣ Step 6: Program Explanation & Reflection

Write a brief paragraph (**3–5 sentences**) explaining your updated program. Describe:
* The program's overall purpose
* The logic behind processing synchronous data fields via parallel lists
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

* [ ] `Assignment-<your name>-Original.py` (Your independent, functional parallel list implementation prior to AI code refinement)
* [ ] `Assignment-<your name>-AI-Improved.py` (Your refined source code after implementing the AI peer-review optimizations)
* [ ] Screenshot of your Original program output (Clear visual confirmation that your baseline parallel list code works)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification that your optimized code works flawlessly)
* [ ] Program Explanation Paragraph (Your 3–5 sentence summary and reflection as indicated in Step 6, submitted either as a separate document or inline text as directed by the portal)