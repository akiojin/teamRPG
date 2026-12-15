#pragma once
#include <string>

enum class TargetType
{
    Single, // ’P‘Ì
    All     // ‘S‘Ì
};

class Attack
{
private:
    std::string name;   // UŒ‚–¼
    float power;        // ˆĞ—Í”{—¦
    int mpCost;         // Á”ïMP
    TargetType target;  // ’P‘Ì^‘S‘Ì

public:
    Attack()
        : name(""), power(1.0f), mpCost(0), target(TargetType::Single)
    {
    }

    Attack(const std::string& name, float power, int mpCost, TargetType target)
        : name(name), power(power), mpCost(mpCost), target(target)
    {
    }

    std::string GetName() const { return name; }
    float GetPower() const { return power; }
    int GetMpCost() const { return mpCost; }
    TargetType GetTarget() const { return target; }
};
