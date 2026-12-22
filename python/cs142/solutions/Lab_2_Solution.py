"""
Name: [Your Name]
Description: Calculates total sale price of 5 distinct retail items using a single print statement.
Course: CS-142 Introduction to Python
"""

TAX_RATE = 0.0925

def main() -> None:
    price_tshirt = 14.95
    price_wireless_mouse = 23.95
    price_coffee_mug = 5.95
    price_notebook = 11.95
    price_charging_cable = 4.95

    subtotal = (
        price_tshirt
        + price_wireless_mouse
        + price_coffee_mug
        + price_notebook
        + price_charging_cable
    )
    sales_tax = subtotal * TAX_RATE
    total = subtotal + sales_tax

    print(
        f"{'T-Shirt:':<18} | ${price_tshirt:>6.2f}\n"
        f"{'Wireless Mouse:':<18} | ${price_wireless_mouse:>6.2f}\n"
        f"{'Coffee Mug:':<18} | ${price_coffee_mug:>6.2f}\n"
        f"{'Notebook:':<18} | ${price_notebook:>6.2f}\n"
        f"{'Charging Cable:':<18} | ${price_charging_cable:>6.2f}\n"
        f"{'-' * 28}\n"
        f"{'Subtotal:':<18} | ${subtotal:>6.2f}\n"
        f"{'Sales Tax:':<18} | ${sales_tax:>6.2f}\n"
        f"{'Total:':<18} | ${total:>6.2f}"
    )

if __name__ == "__main__":
    main()