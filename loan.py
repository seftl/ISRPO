from datetime import date
from decimal import Decimal


def remaining_balance(principal: Decimal, payments: list[Decimal]) -> Decimal:
    if principal <= 0 or any(payment <= 0 for payment in payments):
        raise ValueError("Суммы кредита и платежей должны быть положительными.")
    total_paid = sum(payments, Decimal("0"))
    if total_paid > principal:
        raise ValueError("Сумма погашений превышает сумму кредита.")
    return principal - total_paid
