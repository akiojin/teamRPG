#include "Enemy.h"
#include <algorithm>
#include <utility>
Enemy::Enemy(int id, std::string name, int hp, int field)
    : id_(id), hp_(hp), maxHP_(hp), field_(field), maxField_(field), name_(std::move(name)) {
}
void Enemy::Heal(int amount) { hp_ += std::min(std::max(0, amount), maxHP_ - hp_); }
void Enemy::SetField(int amount)
{
    field_ = std::min(std::max(amount, 0), maxField_);
}
std::string Enemy::GetStatus() const {
    return name_ + " HP: " + std::to_string(hp_) + "/" + std::to_string(maxHP_) + " AT: " + std::to_string(field_);
}
HitResult Enemy::TakeDamage(int damage, HitPart part) {
    if (IsDead() || part != HitPart::Body) return { 0,0,"UŒ‚‘ÎÛ‚ª–³Œø" };
    damage = std::max(0, damage);
    int absorbed = std::min(field_, damage); field_ -= absorbed;
    int dealt = std::min(hp_, damage - absorbed); hp_ -= dealt;
    return { absorbed, dealt, "UŒ‚–½’†" };
}
ActionResult Enemy::Act(const std::vector<TargetInfo>& targets) {
    std::vector<TargetInfo> alive;
    for (const auto& t : targets) if (t.hp > 0) alive.push_back(t);
    if (IsDead() || alive.empty()) return { "s“®‚È‚µ", {} };
    auto result = OnAct(alive); ++turn_; return result;
}

