"""
Interest Calculator with Parallel Lists and File Output
"""

def calculate_interest(loan_amount: float, interest_rate: float) -> float:
    return round(loan_amount * (interest_rate / 100.0), 2)

def main() -> None:
    amounts: list[float] = []
    rates: list[float] = []
    interests: list[float] = []

    print("*** Interest Calculator ***\n")

    while True:
        loan_amount = float(input("Enter loan amount: "))
        interest_rate = float(input("Enter interest rate: "))
        interest = calculate_interest(loan_amount, interest_rate)

        amounts.append(loan_amount)
        rates.append(interest_rate)
        interests.append(interest)

        print(f"Interest amount: {interest:.2f}\n")

        cont = input("Continue? (y/n): ").strip().lower()
        print()
        if cont != "y":
            break

    header = f"{'AMOUNT':<12}{'RATE':>10}{'INTEREST':>14}"
    lines = [header]

    for amt, rate, intr in zip(amounts, rates, interests):
        lines.append(f"{amt:<12.2f}{rate:>10.3f}{intr:>14.2f}")

    report = "\n".join(lines)
    print(report)

    with open("interest_report.txt", "w", encoding="utf-8") as file:
        file.write(report + "\n")

if __name__ == "__main__":
    main()