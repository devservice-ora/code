"""
Dynamic 2D Matrix Analytics Dashboard
"""

import random

def get_total(matrix: list[list[int]]) -> int:
    return sum(sum(row) for row in matrix)

def get_average(matrix: list[list[int]]) -> float:
    total_elements = sum(len(row) for row in matrix)
    return get_total(matrix) / total_elements if total_elements > 0 else 0.0

def get_row_total(matrix: list[list[int]], row_index: int) -> int:
    return sum(matrix[row_index])

def get_column_total(matrix: list[list[int]], col_index: int) -> int:
    return sum(row[col_index] for row in matrix)

def get_highest_in_row(matrix: list[list[int]], row_index: int) -> int:
    return max(matrix[row_index])

def get_lowest_in_row(matrix: list[list[int]], row_index: int) -> int:
    return min(matrix[row_index])

def get_highest_in_column(matrix: list[list[int]], col_index: int) -> int:
    return max(row[col_index] for row in matrix)

def get_lowest_in_column(matrix: list[list[int]], col_index: int) -> int:
    return min(row[col_index] for row in matrix)

def main() -> None:
    print("=== Dynamic 2D Matrix Analytics Dashboard ===")
    rows = int(input("Enter Number of Rows : "))
    cols = int(input("Enter Number of Columns : "))

    if rows <= 0 or cols <= 0:
        print("Error: Rows and columns must be positive integers.")
        return

    # Safe dynamic 2D list construction (no shallow-copy reference aliasing)
    matrix = [[random.randint(1, 99) for _ in range(cols)] for _ in range(rows)]

    # Matrix Data Grid
    print("\n" + "=" * 46)
    print("MATRIX DATA GRID")
    print("=" * 46)
    col_header = " | ".join(f"C{c:<2}" for c in range(cols))
    print(f"{'Row / Col':<10} | {col_header} |")
    print("-" * (14 + cols * 6))
    for r in range(rows):
        row_values = " | ".join(f"{val:>3}" for val in matrix[r])
        print(f"{f'Row {r}':<10} | {row_values} |")

    # Row Analytics
    print("\n" + "=" * 46)
    print("ROW ANALYTICS")
    print("=" * 46)
    print(f"{'Row':<8}{'Lowest':>8}{'Highest':>10}{'Total':>9}{'Average':>11}")
    for r in range(rows):
        r_total = get_row_total(matrix, r)
        r_avg = r_total / cols
        print(
            f"{f'Row {r}':<8}"
            f"{get_lowest_in_row(matrix, r):>8}"
            f"{get_highest_in_row(matrix, r):>10}"
            f"{r_total:>9}"
            f"{r_avg:>11.2f}"
        )

    # Column Analytics
    print("\n" + "=" * 46)
    print("COLUMN ANALYTICS")
    print("=" * 46)
    print(f"{'Column':<8}{'Lowest':>8}{'Highest':>10}{'Total':>9}{'Average':>11}")
    for c in range(cols):
        c_total = get_column_total(matrix, c)
        c_avg = c_total / rows
        print(
            f"{f'Col {c}':<8}"
            f"{get_lowest_in_column(matrix, c):>8}"
            f"{get_highest_in_column(matrix, c):>10}"
            f"{c_total:>9}"
            f"{c_avg:>11.2f}"
        )

    # Overall Matrix Summary
    print("\n" + "=" * 46)
    print("OVERALL MATRIX SUMMARY")
    print("=" * 46)
    print(f"{'Total Rows':<18}: {rows}")
    print(f"{'Total Columns':<18}: {cols}")
    print(f"{'Total Elements':<18}: {rows * cols}")
    print(f"{'Grand Total':<18}: {get_total(matrix)}")
    print(f"{'Overall Average':<18}: {get_average(matrix):.2f}")
    print("=" * 46)

if __name__ == "__main__":
    main()