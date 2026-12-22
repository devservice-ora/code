# 💻 Programming Assignment – Interest Calculator

## 📝 Description

This programming assignment challenges you to develop a Python Interest Calculator that processes loan data, handles structured data storage, and outputs formatted results. You will write a program that prompts the user for a loan amount and an interest rate, calculates the corresponding interest, and dynamically stores these records. The final structured data must be formatted similarly to the console interaction example using Python f-strings and written to both the console and an external output file.

To complete this assignment, you will follow a software development workflow:

* Develop a fully functional, independent original solution.

* Review & Optimize your code by using an AI assistant as a technical peer reviewer.

* Reflect on your implementation choices and the AI's suggestions in a brief written explanation.

## 📋 Problem Description & Specifications

Use concepts from your zyBooks Chapters 1–7, including functions, to write a Python script that calculates loan interest, stores the results dynamically, and displays the final output to both the console and an external file.

### ⚙️ Technical Specifications

* **Interest Formula:** Create a function to calculate the interest using the formula:

  $$
  loan\_amount \times \left(\frac{interest\_rate}{100}\right)
  $$

* **Rounding:** Round the final calculated interest to exactly 2 decimal places.

* **Console Formatting:** Display the loan amount and interest with 2 decimal places, and the rate with 3 decimal places using f-strings (e.g., `f"{value:.2f}"`).

* **Data Storage:** Store the history of each column (Amount, Rate, and Interest) dynamically in separate, parallel lists.

* **User Input Assumption:** You may assume that the user will enter valid decimal values for both the loan amount and the interest rate.

### 🖥️ Console Interaction Example

```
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

## 🚀 Step-by-Step Instructions

### 1️⃣ Step 1: Develop & Validate Your Original Solution

Independently write your Python script (`Lab-<your name>-Original.py`) based on the specifications. Use separate parallel lists to store the calculation history.

* **Hint:** Python lists are built-in and dynamic by default! You can initialize them as empty brackets (e.g., `amounts = []`) and use the `.append()` method to add new calculations as the loop runs.

Run your code locally to ensure it is completely functional before moving on to the AI peer review. Take a clear, legible screenshot of your running original program's console window.

### 2️⃣ Step 2: AI-Assisted Peer Review & Optimization

Present your Python source code to an AI assistant and treat it as a technical peer reviewer. Prompt it to evaluate your code's:

* Runtime efficiency

* Readability

* List usage

* Structure

Evaluate and selectively implement the suggestions. Test your optimized code, saving it as `Lab-<your name>-AI-Improved.py`. Capture a screenshot of this program's output window.

### 3️⃣ Step 3: Program Explanation & Reflection

Write a structured, brief paragraph of **3 to 5 sentences** that covers:

* The overall purpose of your Interest Calculator

* The technical logic of your modular list-based design

* Reflections on the specific optimization suggestions you chose to accept or decline and why

## ✅ Final Sanity Check & Submission Checklist

> **STOP:** Before uploading your files, ensure:
>
> * Both files run without syntax errors. Broken code will receive zero functionality points.
>
> * Your screenshots are sharp and fully readable.
>
> * Your name replaces `<your name>` in your Python filenames exactly.

Ensure you submit the following **5 distinct deliverables**:

* [ ] `Lab-<your name>-Original.py` (Your original fully working independent code)

* [ ] `Lab-<your name>-AI-Improved.py` (Your optimized code post AI peer-review)

* [ ] Screenshot of your original code's execution output

* [ ] Screenshot of your optimized code's execution output

* [ ] Your 3–5 sentence reflection paragraph (submitted inline or as directed)