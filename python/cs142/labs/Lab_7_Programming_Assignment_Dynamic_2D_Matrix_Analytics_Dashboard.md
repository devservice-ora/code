# 💻 Programming Assignment – Dynamic 2D Matrix Analytics Dashboard

## 📝 Program Description

This programming assignment requires you to develop a Python program that dynamically constructs and evaluates a two-dimensional matrix (list of lists) of random integers. The application prompts the user for custom grid dimensions, dynamically generates the 2D list, populates it with random data (using Python's `random` module), and computes comprehensive row, column, and total matrix analytics using specialized functions. The program displays the matrix using a stylized, user-friendly grid layout and summarizes key metrics in a structured console dashboard.

## 📋 Instructions

Write a complete, well-documented Python program that dynamically builds a two-dimensional list of random integers based on user input, processes the data through specific functions, and prints summary metrics.

Complete the TODOs in the program template below:
* `CS-142-final-exam-template.py`

### ⚖️ Course & Academic Integrity Requirements

1. **AI Acceptable Use & Code Ownership:** In accordance with the Course Policy, AI tools may be used solely as learning aids (e.g., concept exploration, logic review). Direct generation or blind copy-pasting of assignment code is strictly prohibited.
2. **Oral Defense & Code Review Prep:** You must be prepared to explain your submitted code line by line during a live code review. If you cannot explain the logic, algorithms, or data structures used, you will not receive credit.
3. **Dynamic 2D List Construction & Reference Safety:** Prompt the user to enter the number of rows and columns. Dynamically construct the 2D list of random integers (e.g., using list comprehensions or nested loops—avoiding shallow-copy reference aliasing such as `[[0] * cols] * rows`), and manage all data structures cleanly.
4. **Meaningful & Creative Formatted Output:** Design a visually appealing, highly readable console output dashboard. Display the matrix elements in a formatted grid with aligned columns (using Python f-strings and width specifiers) and visual borders. Provide meaningful labels, section banners, and structured statistical metrics so the user can easily interpret the analytical data.
5. **Output Metrics:** The program output must display:
   * Total number of rows and columns.
   * Metrics for each row: lowest, highest, and average values.
   * Metrics for each column: lowest, highest, and average values.
   * Grand total and overall average of all elements in the matrix.

## ⚙️ Required Functions

You must define and demonstrate the following functions in your program (using PEP 8 naming conventions and type hints):

* `get_total(matrix: list[list[int]]) -> int`  
  Accepts a 2D list and returns the total sum of all values in the matrix.
* `get_average(matrix: list[list[int]]) -> float`  
  Accepts a 2D list and returns the average of all values in the matrix.
* `get_row_total(matrix: list[list[int]], row_index: int) -> int`  
  Accepts a 2D list and a row index, returning the total sum of values in the specified row.
* `get_column_total(matrix: list[list[int]], col_index: int) -> int`  
  Accepts a 2D list and a column index, returning the total sum of values in the specified column.
* `get_highest_in_row(matrix: list[list[int]], row_index: int) -> int`  
  Accepts a 2D list and a row index, returning the highest value in that row.
* `get_lowest_in_row(matrix: list[list[int]], row_index: int) -> int`  
  Accepts a 2D list and a row index, returning the lowest value in that row.

> **Note:** You are encouraged to define additional helper functions—such as `get_highest_in_column`, `get_lowest_in_column`, or display helpers—to support the required column metrics and keep your code modular.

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

Provide your program's full formatted matrix and dashboard output based on the requirements listed above.

## 🚀 Submission Guidelines & Step-by-Step Instructions

Follow the three-stage development process to complete and submit your programming assignment:

### 1️⃣ Step 1: Develop & Validate Your Original Solution

1. Write and complete the assignment independently based on the course prompts and technical requirements.
2. Execute your script locally using your Python interpreter or IDE.
3. Verify that your program runs successfully and produces the correct output.
4. Take a clear screenshot of your running program's output window.

### 2️⃣ Step 2: AI-Assisted Peer Review & Optimization

1. Once your original script runs successfully, present your source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it to review your code for:
   * Efficiency
   * Readability
   * Pythonic idioms
   * Error handling
   * Structural optimization
3. Evaluate the suggestions provided by the AI. Implement the optimizations that improve your program while maintaining the required core functionality.
4. Run your new, optimized script to verify it works without errors.
5. Take a clear screenshot of your optimized program's output window.

### 3️⃣ Step 3: Comprehensive Technical Reflection

1. Write an in-depth analytical reflection paragraph (**5 to 10 sentences**) explaining your program design and execution.
2. Provide a detailed breakdown of your 2D list construction strategy, nested indexing/iteration logic, and how you avoided common Python pitfalls (such as mutable reference aliasing or index-out-of-range errors).
3. Discuss how conditional routing, boundary condition handling, and modular function architecture were structured to maintain data integrity.
4. Critically evaluate the feedback received from your AI peer reviewer during Step 2, explaining which specific optimizations (such as `try-except` input validation, constant abstraction, PEP 8 improvements, or creative layout formatting) were integrated and why they enhanced maintainability.

## ✅ Final Submission Checklist

Ensure you have gathered all required deliverables and upload all components to your assignment portal:

* [ ] `Assignment-<your name>-Original.py` (Your independent, fully functional source code before AI optimization)
* [ ] `Assignment-<your name>-AI-Improved.py` (Your refined source code after implementing AI peer-review suggestions)
* [ ] Screenshot of your Original program output (Clear visual verification that your original code executed successfully)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification that your optimized code executed successfully)
* [ ] Extended Technical Reflection Paragraph (A 5–10 sentence analytical reflection covering 2D list architecture, reference safety, algorithmic flow, and AI peer-review evaluation)