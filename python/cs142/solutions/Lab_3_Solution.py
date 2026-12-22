"""
Commercial Checking Account Monthly Fee Calculator
"""

MONTHLY_BASE_FEE = 10.00
LOW_BALANCE_THRESHOLD = 400.00
LOW_BALANCE_FEE = 15.00

def main() -> None:
    beginning_balance = float(input("Enter beginning balance: $"))
    checks_written = int(input("Enter number of checks written: "))

    if checks_written < 0:
        print("Error: Number of checks written cannot be negative.")
        return

    if beginning_balance < 0:
        print("URGENT: Your account is overdrawn!")

    if checks_written < 20:
        check_fee_rate = 2.50
    elif checks_written < 40:
        check_fee_rate = 1.50
    elif checks_written < 60:
        check_fee_rate = 1.00
    else:
        check_fee_rate = 0.50

    check_fees = checks_written * check_fee_rate
    low_balance_fee = LOW_BALANCE_FEE if beginning_balance < LOW_BALANCE_THRESHOLD else 0.00
    total_service_fees = MONTHLY_BASE_FEE + check_fees + low_balance_fee

    print("\n--- Monthly Service Charge Summary ---")
    print(f"{'Base Monthly Fee:':<24} ${MONTHLY_BASE_FEE:>8.2f}")
    print(f"{'Check Fees:':<24} ${check_fees:>8.2f} ({checks_written} @ ${check_fee_rate:.2f})")
    print(f"{'Low Balance Fee:':<24} ${low_balance_fee:>8.2f}")
    print(f"{'-' * 34}")
    print(f"{'Total Service Charges:':<24} ${total_service_fees:>8.2f}")

if __name__ == "__main__":
    main()