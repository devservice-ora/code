"""
Savings Account Ledger with Parallel Lists
"""

import sys

MAX_MONTHS = 100
BONUS_DEPOSIT = 50.00

def main() -> None:
    monthly_deposits: list[float] = []
    monthly_withdrawals: list[float] = []
    monthly_interest: list[float] = []
    closing_balances: list[float] = []

    annual_interest_rate = float(
        input("Enter the annual interest rate as a decimal (e.g., 0.05 for 5%): ")
    )
    starting_balance = float(input("Enter the starting balance of your account: $"))

    if starting_balance < 0:
        print("Error: Starting balance cannot be negative.")
        sys.exit(1)

    number_of_months = int(
        input("Enter the number of months that your bank account has been open: ")
    )

    if not (1 <= number_of_months <= MAX_MONTHS):
        print(f"Error: Number of months must be between 1 and {MAX_MONTHS}.")
        sys.exit(1)

    current_balance = starting_balance

    for i in range(number_of_months):
        deposit = float(input(f"Enter the amount deposited during month {i + 1}: $"))
        withdrawal = float(input(f"Enter the amount withdrawn during month {i + 1}: $"))

        monthly_deposits.append(deposit)
        monthly_withdrawals.append(withdrawal)

        current_balance += deposit - withdrawal
        if current_balance < 0:
            print("Account closed due to negative balance.")
            sys.exit(1)

        interest = (annual_interest_rate / 12.0) * current_balance
        monthly_interest.append(interest)
        current_balance += interest
        closing_balances.append(current_balance)

    # Append Special Account Loyalty Bonus Item
    print("\n--- Applying Account Loyalty Bonus Item ---")
    monthly_deposits.append(BONUS_DEPOSIT)
    monthly_withdrawals.append(0.00)
    monthly_interest.append(0.00)
    current_balance += BONUS_DEPOSIT
    closing_balances.append(current_balance)

    # Process parallel lists for totals
    total_deposits = 0.0
    total_withdrawals = 0.0
    total_interest_earned = 0.0

    for dep, wdr, intr in zip(monthly_deposits, monthly_withdrawals, monthly_interest):
        total_deposits += dep
        total_withdrawals += wdr
        total_interest_earned += intr

    final_savings_balance = closing_balances[-1]

    # Output formatted transaction ledger
    print("\n" + "=" * 56)
    print(f"{'TRANSACTION HISTORY LOG':^56}")
    print("=" * 56)
    print(f"{'Month':<7}{'Deposit':>12}{'Withdrawal':>13}{'Interest':>11}{'Balance':>13}")
    print("-" * 56)

    for idx, (dep, wdr, intr, bal) in enumerate(
        zip(monthly_deposits, monthly_withdrawals, monthly_interest, closing_balances),
        start=1,
    ):
        print(f"{idx:<7}${dep:>10.2f} ${wdr:>11.2f} ${intr:>9.2f} ${bal:>11.2f}")

    print("=" * 56)
    print(f"{'The final savings account balance is:':<42} ${final_savings_balance:>10.2f}")
    print(f"{'The total amount you have deposited is:':<42} ${total_deposits:>10.2f}")
    print(f"{'The total amount you have withdrawn is:':<42} ${total_withdrawals:>10.2f}")
    print(f"{'The total amount of interest earned is:':<42} ${total_interest_earned:>10.2f}")

if __name__ == "__main__":
    main()