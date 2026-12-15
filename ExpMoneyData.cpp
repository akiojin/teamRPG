#include "ExpMoneyData.h"
#include <limits>

// 現在の経験値を読み取る。
int ExpMoneyData::GetExp() const
{
    // 保存している経験値をそのまま返す。
    return exp;
}

// 現在の所持金を読み取る。
int ExpMoneyData::GetMoney() const
{
    // 保存している所持金をそのまま返す。
    return money;
}

// 獲得した分だけ経験値を増やす。
bool ExpMoneyData::AddExp(int amount)
{
    // 負の値か、現在の経験値に足せる最大量を超えているかを調べる。
    if (amount < 0 || amount > std::numeric_limits<int>::max() - exp)
    {
        // 経験値を更新せず、加算に失敗したことを返す。
        return false;
    }

    // 現在の経験値に獲得量を足す。
    exp += amount;
    // 加算に成功したことを返す。
    return true;
}

// 獲得した金額だけ所持金を増やす。
bool ExpMoneyData::AddMoney(int amount)
{
    // 負の金額か、現在の所持金に足せる最大額を超えているかを調べる。
    if (amount < 0 || amount > std::numeric_limits<int>::max() - money)
    {
        // 所持金を更新せず、加算に失敗したことを返す。
        return false;
    }

    // 現在の所持金に獲得した金額を足す。
    money += amount;
    // 加算に成功したことを返す。
    return true;
}

// 支払える金額であれば、所持金から差し引く。
bool ExpMoneyData::SpendMoney(int amount)
{
    // 負の金額か、所持金が支払い額に足りないかを調べる。
    if (amount < 0 || amount > money)
    {
        // 所持金を更新せず、支払いに失敗したことを返す。
        return false;
    }

    // 現在の所持金から支払い額を引く。
    money -= amount;
    // 支払いに成功したことを返す。
    return true;
}
