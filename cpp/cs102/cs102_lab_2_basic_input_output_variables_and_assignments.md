# 💻 Programming Assignment – Basic Input/Output, Variables, and Assignments

## 🎯 Objective

This assignment covers the basics of using variables, named constants, arithmetic calculations, and formatted console output in **CS-102 Introduction to C++**. You will build a simple store checkout program that:

* **Creates Constants and Variables:** Set up named constants for fixed rates (like sales tax) and five variables to store the dollar amounts of distinct retail items.
* **Performs Math Calculations:** The program adds the items to find the subtotal, calculates $9.25\%$ sales tax, and sums them for the final total.
* **Prints the Receipt:** Finally, it prints the entire receipt neatly aligned on the screen, with all prices rounded to two decimal places using `<iomanip>`.

Please follow the step-by-step instructions outlined below. Once you have verified that your original code compiles and runs successfully, use an AI assistant as a peer reviewer to optimize your work.

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, a proper header comment block, and `main()`.
2. **Declare Constants and Variables:** Use `constexpr` or `const` in `SCREAMING_SNAKE_CASE` for fixed values (e.g., `TAX_RATE`) and descriptive `camelCase` `double` variables for item prices and totals without magic numbers.
3. **Perform Arithmetic Calculations:** Compute subtotals, sales tax, and final totals accurately using assignment statements.
4. **Format Console Output:** Use `<iomanip>` manipulators (`fixed`, `setprecision(2)`, `setw`, `left`, `right`) to produce clean, aligned, receipt-style output.
5. **Leverage AI for Code Review:** Prompt an AI coding assistant to refactor variable names and improve output formatting, then verify the optimized code from the command line.

## 📌 Program Requirements

To earn full credit, your C++ solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.
2. **Named Constants:** Define the tax rate as a named constant using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (`TAX_RATE = 0.0925`). Do **not** use hardcoded literal "magic numbers" in your calculations.
3. **Variable Initialization:** Declare and initialize all five item price variables and calculation variables (`subtotal`, `salesTax`, `total`) as `double`.
4. **Formatted Output:** Include `<iomanip>` and use `fixed` and `setprecision(2)` to display all monetary values rounded to two decimal places.
5. **Receipt Alignment:** Align labels and dollar amounts neatly to match the **Sample Output** below.
6. **Compilation & Verification:** Compile and run both your original and AI-improved `.cpp` files from the terminal (e.g., `g++ -std=c++17 file.cpp -o app && ./app`).

## 🖥️ Sample Output

```text
T-Shirt:        $14.95
Wireless Mouse: $23.95
Coffee Mug:     $5.95
Notebook:       $11.95
Charging Cable: $4.95
Subtotal:       $61.75
Sales Tax:      $5.71
Total:          $67.46
```

## 🚀 Step-by-Step Instructions

### 1️⃣ Step 1: Open Your IDE or Text Editor

Open your preferred C++ programming environment (e.g., VS Code, CLion, Visual Studio, Xcode, or Code::Blocks). Create a new file and save your initial workspace draft as:

* `Assignment-<your name>-Original.cpp`

### 2️⃣ Step 2: Add the Header Comment Block

Paste and fill out the header comment block at the very top of your `.cpp` file. Replace the placeholders with your actual details:

```cpp
// ************************************************************
// Name: [Your Name]
// Description: Calculates total sale price of 5 distinct
//              retail items and prints a formatted receipt.
// Course: CS-102 Introduction to C++
// Due Date: [Due Date]
// ************************************************************
```

### 3️⃣ Step 3: Write Your Initial (Original) Code

Use the starter template below to write your initial program. Fill in each `TODO` section using basic sequential variables (`item1` through `item5`), your named constant `TAX_RATE`, and formatted output.

```cpp
#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // 1. Constants (Required)
    // TODO: Define TAX_RATE using constexpr or const (do NOT use magic numbers).


    // 2. Variables
    // TODO: Declare and initialize 5 double variables for the item prices
    double item1 = 0.0;
    double item2 = 0.0;
    double item3 = 0.0;
    double item4 = 0.0;
    double item5 = 0.0;

    // 3. Processing / Calculation
    // TODO: Calculate subtotal, salesTax, and total using your variables and constant
    double subtotal = 0.0;
    double salesTax = 0.0;
    double total = 0.0;

    // 4. Formatted Output
    cout << fixed << setprecision(2);
    cout << "\n--- Receipt Summary ---\n";
    // TODO: Print each item, subtotal, salesTax, and total
    cout << "Item 1   : $" << item1 << "\n";
    cout << "Subtotal : $" << subtotal << "\n";
    cout << "Tax      : $" << salesTax << "\n";
    cout << "Total    : $" << total << "\n";

    return 0;
}
```

Compile and run this program in your terminal, verify it works, and take a screenshot of your console output.

### 4️⃣ Step 4: Ask AI to Improve Your Program

Once you have a working baseline, copy your entire code block and submit it to an AI assistant with a refinement prompt.

> **Example prompt to send the AI:**
>
> *"Here is a working C++ program for my intro class using `using namespace std;`. Please review it and provide an optimized, professional version. Specifically, help me refactor `item1` through `item5` into descriptive `camelCase` variables representing real store items, keep `TAX_RATE` as a named `constexpr` constant, improve the console alignment using `<iomanip>` (`setw`, `left`) so it looks like a real receipt, and explain the code changes."*

### 5️⃣ Step 5: Apply the AI-Enhanced Code

Review the AI's feedback. Create a brand-new file named `Assignment-<your name>-AI-Improved.cpp` and implement the cleaner, self-documenting code using the same template structure:

```cpp
#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // 1. Constants (Required)
    // TODO: Define TAX_RATE using constexpr or const.


    // 2. Variables
    // TODO: Replace with descriptive camelCase item price variables
    double tshirtPrice = 0.0;
    double wirelessMousePrice = 0.0;
    double coffeeMugPrice = 0.0;
    double notebookPrice = 0.0;
    double chargingCablePrice = 0.0;

    // 3. Processing / Calculation
    // TODO: Calculate subtotal, salesTax, and total using descriptive names


    // 4. Formatted Output
    // TODO: Polish receipt output using fixed, setprecision(2), left, and setw()


    return 0;
}
```

### 6️⃣ Step 6: Compile, Run, and Take Your Screenshots

Compile and run both programs from the command line to guarantee there are no hidden syntax or logic errors. Confirm both console outputs match the exact mathematical target:

* **Subtotal:** $\$61.75$
* **Sales Tax:** $\$5.71$
* **Total:** $\$67.46$

Capture crisp screenshots of both execution windows (showing your terminal prompt) and save them as `.jpg` or `.png` files.

## 4️⃣ Reflection – What Have You Learned?

* **Task:** Write a short reflection (3–5 sentences) summarizing what you learned from completing this assignment.
* **Questions to Answer:**
  * What new C++ concepts did you learn or reinforce? *(e.g., named constants, `camelCase` variable naming, `<iomanip>` alignment with `setw`)*
  * How did the AI peer review improve your code's readability and output formatting?

## ✅ Final Submission Checklist

Before submitting, ensure you have gathered all required deliverables. Upload all components to your class assignment portal:

* [ ] `Assignment-<your name>-Original.cpp` (Your independent, fully functional source code before AI optimization)
* [ ] `Assignment-<your name>-AI-Improved.cpp` (Your refined source code after implementing the AI peer-review suggestions)
* [ ] Screenshot of your Original program output (Clear visual verification with terminal prompt visible)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification with terminal prompt visible)
* [ ] Program Explanation & Reflection Paragraph (Your summary of what you learned, submitted either as a separate document or inline text as directed by the portal)

> **Note:** Missing any of the deliverables above will result in an incomplete submission or a deduction in grading points.