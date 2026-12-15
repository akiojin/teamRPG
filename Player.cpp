#include "Player.h"

#include <algorithm>
#include <random>

void Player::Init(const PlayerData& data)
{
    mData = data;
    mStar = 1;
    ApplyStar();
}

void Player::ApplyStar()
{
    // 星ごとのステータス倍率（仮の値）。星1＝等倍、星2＝1.5倍、星3＝2倍。
    static const double kStarRates[] = { 1.0, 1.0, 1.5, 2.0 };

    const double rate = kStarRates[mStar];
    mMaxHp = static_cast<int>(mData.maxHp * rate);
    mMaxMp = static_cast<int>(mData.maxMp * rate);
    mAttack = static_cast<int>(mData.attack * rate);
    mDefense = static_cast<int>(mData.defense * rate);
    mSpeed = static_cast<int>(mData.speed * rate);
    mHp = mMaxHp;
    mMp = mMaxMp;
}

void Player::SetStar(int star)
{
    mStar = std::max(1, std::min(3, star));
    ApplyStar();
}

Player::AttackResult Player::CalcAttackDamage(int targetDefense) const
{
    int damage = std::max(0, mAttack - targetDefense);

    // クリティカル抽選（0～99 の乱数がクリティカル率未満なら当たり）。
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> roll(0, 99);
    const bool critical = roll(rng) < mData.critRate;

    if (critical)
    {
        damage = static_cast<int>(damage * mData.critMultiplier);
    }
    return { damage, critical };
}

const std::vector<Skill>& Player::GetSkillList() const
{
    return GetSkills(mData.name);
}

bool Player::UseSkill(size_t skillIndex, int targetDefense, AttackResult& result)
{
    const auto& skills = GetSkillList();
    if (skillIndex >= skills.size()) return false;

    const Skill& skill = skills[skillIndex];
    if (!UseMp(skill.mpCost)) return false; // MPが足りなければ使えない

    int damage = std::max(0, static_cast<int>(mAttack * skill.powerRate) - targetDefense);

    // 通常攻撃と同じクリティカル判定。
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> roll(0, 99);
    const bool critical = roll(rng) < mData.critRate;
    if (critical)
    {
        damage = static_cast<int>(damage * mData.critMultiplier);
    }

    result = { damage, critical };
    return true;
}

void Player::TakeDamage(int amount)
{
    mHp -= amount;
    if (mHp < 0) mHp = 0;
}

int Player::HealHp(int amount)
{
    const int before = mHp;
    mHp = std::min(mMaxHp, mHp + amount);
    return mHp - before;
}

int Player::HealMp(int amount)
{
    const int before = mMp;
    mMp = std::min(mMaxMp, mMp + amount);
    return mMp - before;
}

bool Player::UseMp(int amount)
{
    if (mMp < amount) return false;
    mMp -= amount;
    return true;
}

int StarFromCopies(int copies)
{
    if (copies >= 9) return 3; // 星1×9（星2×3）
    if (copies >= 3) return 2; // 星1×3
    if (copies >= 1) return 1;
    return 0;
}
