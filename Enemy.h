#pragma once
#include <string>
#include <vector>
#include <memory>

// 戦闘管理側から渡す読み取り専用の機体情報。Playerクラスには依存しない。
struct TargetInfo {
    int id; // 戦闘中に変化しない一意のID
    int hp;
    int bind = 0;
    int infection = 0;
    int trapped = 0;
};
enum class EffectType { Damage, Corrosion, Bind, ReleaseBind, Trap, Infection };
struct Effect { EffectType type; int targetId; int value; };
struct ActionResult { std::string message; std::vector<Effect> effects; };
enum class HitPart { Body, Alpha, Beta };
struct HitResult { int fieldDamage = 0; int hpDamage = 0; std::string message; };

class Enemy {
public:
    virtual ~Enemy() = default;
    int GetID() const { return id_; }
    const std::string& GetName() const { return name_; }
    int GetHP() const { return hp_; }
    int GetMaxHP() const { return maxHP_; }
    int GetField() const { return field_; }
    int GetTurn() const { return turn_; }
    virtual bool IsDead() const { return hp_ == 0; }
    virtual std::string GetIntent() const = 0;
    virtual std::string GetStatus() const;
    virtual HitResult TakeDamage(int damage, HitPart part = HitPart::Body);
    // 実際に適用されたHPダメージを通知（吸収攻撃用）。
    virtual void NotifyDamageDealt(int targetId, int actualDamage) {}
    ActionResult Act(const std::vector<TargetInfo>& targets);
protected:
    Enemy(int id, std::string name, int hp, int field);
    virtual ActionResult OnAct(const std::vector<TargetInfo>& targets) = 0;
    int Cycle(int length) const { return (turn_ - 1) % length; }
    bool Below(int percent) const { return hp_ * 100 <= maxHP_ * percent; }
    void Heal(int amount);
    void SetField(int amount);
    int id_, hp_, maxHP_, field_, maxField_, turn_ = 1;
    std::string name_;
};

