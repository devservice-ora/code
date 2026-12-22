# 💻 Programming Assignment – Branches and Decision-Making

## 📝 Assignment Overview

In this assignment, you will create a Python application to calculate monthly fees for commercial checking accounts based on a bank's pricing model.

This project will help you practice using conditional logic (like `if`-`elif`-`else` statements), simple math, and checking user input for errors. You will need to calculate fees based on the number of checks written, determine whether any low-balance fees apply, and correctly handle user input errors (such as negative check counts or overdrafts).

## 📋 Problem Description & Logic Requirements

A bank charges $\$10$ per month plus the following tiered check fees for a commercial checking account:

* $\$2.50$ each for fewer than 20 checks
* $\$1.50$ each for 20–39 checks
* $\$1.00$ each for 40–59 checks
* $\$0.50$ each for 60 or more checks

### ⚙️ Additional Fees & Input Validation Constraints

1. **Low Balance Fee:** The bank charges an extra $\$15$ if the account balance falls below $\$400$ *(evaluated before any check fees are applied)*.
2. **Input Validation A:** Do not accept a negative value for the number of checks written.
3. **Input Validation B:** If a negative value is given for the beginning balance, display an urgent message indicating the account is overdrawn.

Your program must prompt the user for the beginning balance and the number of checks written, compute the final fees, and display the total monthly service charges.

## 🚀 Step-by-Step Instructions

To receive full credit for this programming assignment, you must strictly follow this three-stage development process before uploading your files:

### 1️⃣ Step 1: Develop & Validate Your Original Solution

1. Write and complete the assignment independently based on the course prompts and technical requirements.
2. Run your code locally using your preferred Python IDE or terminal.
3. Verify that your program runs successfully and produces the correct output.
   * **Note:** Your original code must be fully functional before moving to the AI review stage.

### 2️⃣ Step 2: AI-Assisted Peer Review & Optimization

1. Once your original code runs successfully, present your source code to an AI assistant.
2. Treat the AI as a technical peer reviewer. Prompt it to review your code for:
   * Efficiency
   * Readability
   * Error handling
   * Pythonic structure *(e.g., using proper naming conventions or simplified conditionals)*
3. Evaluate the suggestions provided by the AI. Implement the optimizations that improve your program while maintaining the required core functionality.
4. Run your new, optimized code to verify it works flawlessly.
5. Take a clear screenshot of your optimized program's output window.

### 3️⃣ Step 3: Program Explanation & Reflection

1. Write a brief paragraph (**3–5 sentences**) explaining your program.
2. Describe the program's overall purpose, the logic behind your technical approach, and how you integrated or evaluated the feedback from your AI peer reviewer.

## 🔍 Final Review Before Submission

Before uploading your files to the assignment portal, perform one final sanity check:

* **Does it run?** Ensure both `.py` files execute without syntax errors. Code that crashes will not receive full credit.
* **Are the screenshots clear?** Make sure your terminal output screenshots are legible and clearly display the successful execution of your programs.
* **Are the files named correctly?** Double-check that your name replaces `<your name>` in the filenames exactly as specified below.

## ✅ Final Submission Checklist

Before submitting, ensure you have gathered all required deliverables. Upload all components to your class assignment portal:

* [ ] `Assignment-<your name>-Original.py` (Your independent, fully functional source code before AI optimization)
* [ ] `Assignment-<your name>-AI-Improved.py` (Your refined source code after implementing the AI peer-review suggestions)
* [ ] Screenshot of your Original program output (Clear visual verification that your original code executed successfully)
* [ ] Screenshot of your AI-Improved program output (Clear visual verification that your optimized code executed successfully)
* [ ] Program Explanation Paragraph (Your summary and reflection as indicated in Step 3, submitted either as a separate document or inline text as directed by the portal)

> **Note:** Missing any of the deliverables above will result in an incomplete submission or a deduction in grading points.