from datetime import date
from decimal import Decimal


def remaining_balance(principal: Decimal, payments: list[Decimal]) -> Decimal:
    if principal <= 0 or any(payment <= 0 for payment in payments):
        raise ValueError("Суммы кредита и платежей должны быть положительными.")
    total_paid = sum(payments, Decimal("0"))
    if total_paid > principal:
        raise ValueError("Сумма погашений превышает сумму кредита.")
    return principal - total_paid


def is_overdue(balance: Decimal, due_date: date, checked_on: date) -> bool:
    return balance > 0 and checked_on > due_date


if __name__ == "__main__":
    balance = remaining_balance(Decimal("100000"), [Decimal("25000"), Decimal("15000")])
    overdue = is_overdue(balance, date(2026, 12, 1), date(2026, 12, 7))
    print(f"Остаток долга: {balance:.2f} руб.")
    print("Есть просрочка." if overdue else "Просрочки нет.")
