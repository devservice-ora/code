# 💻 Programming Assignment – C++ Development Environment and AI Copilot Setup

## 🎯 Objective

Set up the foundational tools, C++ compiler, environments, and AI assistants you will need to successfully complete programming assignments throughout **CS-102 Introduction to C++**.

## 🎓 Learning Outcomes

Upon completing this assignment, you will be able to:

1. **Select and Configure Tools:** Evaluate and configure a C++ IDE/editor, compiler toolchain, and AI coding assistant suitable for command-line compilation and debugging.

2. **Apply Core C++ Syntax:** Structure a complete C++ program using `using namespace std;`, properly typed and initialized `camelCase` variables, and `SCREAMING_SNAKE_CASE` named constants (`constexpr` or `const`) without magic numbers.

3. **Implement Input Validation:** Read user input via `cin`, detect invalid data types or out-of-range values, report errors using `cerr`, and exit gracefully with a non-zero status code (`return 1;`).

4. **Use Conditional Logic:** Implement branching (`if`/`else`) to compute standard and overtime gross pay based on named threshold and multiplier constants.

5. **Format Console Output:** Use `<iomanip>` manipulators (`fixed` and `setprecision(2)`) to produce clean, aligned, currency-formatted output.

6. **Verify via Terminal:** Compile, execute, and verify a C++ source file from the command line.

## 📋 Instructions

Please complete the following four parts and submit your responses in a single document.

## 📌 Program Requirements

To earn full credit on the coding portion, your solution must satisfy all of the following requirements:

1. **Namespace Directive:** Include `using namespace std;` instead of prefixing standard library names with `std::`.

2. **Named Constants:** Define all required named constants using `constexpr` or `const` in `SCREAMING_SNAKE_CASE` (`STANDARD_HOURS = 40.0`, `OVERTIME_MULTIPLIER = 1.5`, `MIN_HOURS = 0.0`, `MAX_HOURS = 168.0`). Do **not** use hardcoded literal "magic numbers" in your validation or calculation logic.

3. **Variable Initialization:** Declare and initialize `hours`, `rate`, and `grossPay` as `double` variables set to `0.0` using descriptive `camelCase` names.

4. **Input Validation:**

   * Prompt for and validate `hours` using `cin`. Ensure the input is a valid number between `MIN_HOURS` and `MAX_HOURS`. If invalid, print an error message to `cerr` and exit with `return 1;`.

   * Prompt for and validate `rate` using `cin`. Ensure the input is a valid non-negative number (`>= 0.0`). If invalid, print an error message to `cerr` and exit with `return 1;`.

5. **Overtime Calculation:** If `hours > STANDARD_HOURS`, calculate regular pay for the first 40 hours plus overtime pay at `1.5` times the hourly rate for the remaining hours. Otherwise, calculate regular pay (`hours * rate`).

6. **Formatted Output:** Include `<iomanip>` and use `fixed` and `setprecision(2)` to display `hours`, `rate`, and `grossPay` rounded to two decimal places in the summary format shown in **Sample Output**.

### 1️⃣ Part 1: C++ IDE Selection

You may use any C++ Integrated Development Environment (IDE) or code editor (with a C++ compiler such as `g++`, `clang++`, or MSVC) for this class.

* **Task:** Research and choose a C++ IDE to use for your assignments.

* **Questions to Answer:**

  * What were your top choices? *(e.g., Visual Studio Code, CLion, Visual Studio, Xcode, Code::Blocks)*

  * Which one did you ultimately select, and why? *(Consider factors like compiler setup, debugging tools, user interface, and integrations.)*

### 2️⃣ Part 2: AI Copilot Selection

You are encouraged to use AI as a copilot to assist you with your programming tasks, code reviews, and debugging in this class. Several AI tools are available for developers.

* **Task:** Choose an AI tool to help you code this semester.

* **Questions to Answer:**

  * Which AI tool do you plan to use?

  * Why did you choose it over other options?

### 3️⃣ Part 3: Environment Verification

* **Task:** Using the starter template and the **Quick Guide** below, solve the **Payroll Calculator** problem by completing the C++ program, compiling it, and running it in your environment. Capture a screenshot showing both your code/editor and the program output.

* **Screenshot Requirement:** Ensure the **terminal prompt** (showing your compile and run commands, e.g., `g++ -std=c++17 main.cpp -o main && ./main`) is clearly visible in the screenshot to verify your environment is ready for command-line operations.

### Starter Template

```
#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // 1. Constants (Required)
    // TODO: Define all required named constants using constexpr or const.
    //       (STANDARD_HOURS, OVERTIME_MULTIPLIER, MIN_HOURS, MAX_HOURS).
    //       Do NOT use "magic numbers" in your logic below.


    // 2. Variables
    // TODO: Rename and initialize input variables
    double input1 = 0.0;
    double input2 = 0.0;

    // 3. Input & Validation
    // TODO: Update prompt, variable, and valid range check using your constants
    cout << "Enter first value (min - max): ";
    if (!(cin >> input1) || input1 < MIN_VALUE || input1 > MAX_VALUE) {
        cerr << "Error: Please enter a valid number within the specified range.\n";
        return 1;
    }

    // TODO: Update prompt, variable, and valid range check
    cout << "Enter second value: ";
    if (!(cin >> input2) || input2 < 0.0) {
        cerr << "Error: Please enter a non-negative value.\n";
        return 1;
    }

    // 4. Processing / Calculation
    // TODO: Implement standard and conditional calculation logic using your constants
    double result = 0.0;
    if (input1 > THRESHOLD_VALUE) {
        double excess = input1 - THRESHOLD_VALUE;
        result = (THRESHOLD_VALUE * input2) + (excess * input2 * MULTIPLIER_VALUE);
    } else {
        result = input1 * input2;
    }

    // 5. Formatted Output
    cout << fixed << setprecision(2);
    cout << "\n--- Summary ---\n";
    cout << "Input 1 : " << input1 << "\n";
    cout << "Input 2 : " << input2 << "\n";
    cout << "Result  : " << result << "\n";

    return 0;
}

```

### 📝 Quick Guide: Variables, Input, and Output in C++

Because this program includes `using namespace std;`, you do not need to add the `std::` prefix before `cin`, `cout`, `cerr`, `fixed`, or `setprecision`.

#### 1. Defining Constants & Variables

* **Constants:** Use `constexpr` or `const` with uppercase names (`SCREAMING_SNAKE_CASE`) for fixed values that will not change while the program runs.

  ```
  constexpr double STANDARD_HOURS = 40.0;
  constexpr double OVERTIME_MULTIPLIER = 1.5;
  constexpr double MIN_HOURS = 0.0;
  constexpr double MAX_HOURS = 168.0;
  
  ```

* **Variables:** Choose the appropriate data type (`double` for decimals like hours or money, `int` for whole numbers) and initialize them to a starting value (`0.0` or `0`) using descriptive `camelCase` names.

  ```
  double hours = 0.0;
  double rate = 0.0;
  double grossPay = 0.0;
  
  ```

#### 2. Reading & Validating Input

Use `cout` to prompt the user clearly, and `cin >>` to store what they type into your variable. Wrapping `cin >>` inside an `if` statement checks both that the user typed a valid number and that it falls within an acceptable range.

```
cout << "Enter hours worked (0 - 168): ";
if (!(cin >> hours) || hours < MIN_HOURS || hours > MAX_HOURS) {
    cerr << "Error: Please enter a valid number of hours between 0 and 168.\n";
    return 1; // Exit the program with an error code
}

```

* **Why `!(cin >> hours)`?** If the user enters letters instead of a number, `cin` fails and enters an error state; the `!` catches that failure immediately.

* **Why `cerr`?** `cerr` prints error messages to the standard error stream rather than standard output.

#### 3. Formatting Output

Use `cout <<` to display text and variable values. Include `<iomanip>` so you can format floating-point numbers (like currency) to display two decimal places.

```
cout << fixed << setprecision(2);
cout << "\n--- Payroll Summary ---\n";
cout << "Hours Worked : " << hours << "\n";
cout << "Hourly Rate  : $" << rate << "\n";
cout << "Gross Pay    : $" << grossPay << "\n";

```

* `fixed` forces standard decimal notation (e.g., `1200.00` instead of `1.2e+03`).

* `setprecision(2)` sets the number of digits displayed after the decimal point.

### 🖥️ Sample Output

**Normal Run (with overtime):**

```
Enter hours worked (0 - 168): 45
Enter hourly rate ($): 20

--- Payroll Summary ---
Hours Worked : 45.00
Hourly Rate  : $20.00
Gross Pay    : $950.00

```

**Validation Error Run:**

```
Enter hours worked (0 - 168): 200
Error: Please enter a valid number of hours between 0 and 168.

```

### 4️⃣ Part 4: Reflection – What Have You Learned?

* **Task:** Write a short reflection (3–5 sentences) summarizing what you learned from completing this assignment.

* **Questions to Answer:**

  * What new C++ concepts or terminal skills did you learn or reinforce? *(e.g., named constants, input validation, `cerr`, `iomanip`, compiling from the command line)*

  * What challenges did you encounter while setting up your environment or writing the program, and how did you solve them?

## ✅ Submission Guidelines & Checklist

Before uploading to the course submission portal, ensure your submission meets the following requirements:

* \[ \] Create a single document (`.txt`, `.pdf`, or `.docx`) containing your written responses for **Part 1**, **Part 2**, and **Part 4**.

* \[ \] Insert your screenshot for **Part 3** directly into the same document.

* \[ \] Ensure your **name** is at the top of the document.

* \[ \] Upload the completed document to the course submission portal before the deadline.