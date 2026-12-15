#pragma once

// チームが獲得した経験値と、支払いに使える所持金を管理する。
class ExpMoneyData
{
public:
    // 現在の経験値を返す。
    int GetExp() const;
    // 現在の所持金を返す。
    int GetMoney() const;

    // 経験値を加える。負の値や int の上限を超える加算は false を返す。
    bool AddExp(int amount);
    // 所持金を増やす。負の金額や int の上限を超える加算は false を返す。
    bool AddMoney(int amount);
    // 所持金から支払う。負の金額や残高不足の場合は false を返す。
    bool SpendMoney(int amount);

private:
    // 獲得した経験値。初期値は 0。
    int exp = 0;
    // 支払いに使える所持金。初期値は 0。
    int money = 0;
};
