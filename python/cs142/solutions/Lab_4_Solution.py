"""
Savings Account Balance Simulation
"""

import sys

def main() -> None:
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

    updated_balance = starting_balance
    total_deposits = 0.0
    total_withdrawals = 0.0
    total_interest_earned = 0.0

    for month in range(1, number_of_months + 1):
        deposit = float(input(f"Enter the amount deposited during month {month}: $"))
        withdrawal = float(input(f"Enter the amount withdrawn during month {month}: $"))

        updated_balance += deposit - withdrawal
        total_deposits += deposit
        total_withdrawals += withdrawal

        if updated_balance < 0:
            print("Account closed due to negative balance.")
            sys.exit(1)

        monthly_interest = (annual_interest_rate / 12.0) * updated_balance
        total_interest_earned += monthly_interest
        updated_balance += monthly_interest

    print("\n" + "-" * 52)
    print(f"{'The ending balance of your account is:':<40} ${updated_balance:>10.2f}")
    print(f"{'The total amount you have deposited is:':<40} ${total_deposits:>10.2f}")
    print(f"{'The total amount you have withdrawn is:':<40} ${total_withdrawals:>10.2f}")
    print(f"{'The total amount of interest earned is:':<40} ${total_interest_earned:>10.2f}")

if __name__ == "__main__":
    main()